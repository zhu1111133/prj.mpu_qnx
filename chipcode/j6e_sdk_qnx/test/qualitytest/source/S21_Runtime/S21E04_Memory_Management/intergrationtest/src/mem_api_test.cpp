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
#include <sys/socket.h>
#include <hb_mem_mgr.h>
#include <hb_mem_err.h>
#include <hbmem.h>
#include "include/common.h"
#define gettid() syscall(SYS_gettid)

#define TAG "[MemApiTest]"

#define QUEUE_ITEM_CNT 5
#define BACKEND_TYPE_RAW(backend)	(((uint64_t)backend >> 24) & 0xFFu)
#define ENV_HBMEM_CACHEABLE "HBMEM_CACHEABLE"

using namespace ::testing;

namespace memApi {
namespace test {

typedef struct MemApiTestContext {
} MemApiTestContext;

class MemApiTest:public testing::Test {
protected:
static void SetUpTestCase() {
    std::cout<<"Setup MemApiTest test case"<<std::endl;
}

static void TearDownTestCase() {
    std::cout<<"Tear down MemApiTest test case"<<std::endl;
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

TEST_F(MemApiTest, test_hbmem_version) {
	uint32_t major, minor, patch;

	ASSERT_EQ(hbmem_version(NULL, NULL, NULL), (int32_t)-1);
	ASSERT_EQ(hbmem_version(NULL, &minor, &patch), (int32_t)-1);
	ASSERT_EQ(hbmem_version(&major, NULL, &patch), (int32_t)-1);
	ASSERT_EQ(hbmem_version(&major, &minor, NULL), (int32_t)-1);
	ASSERT_EQ(hbmem_version(&major, &minor, &patch), 0);
	printf("%s Get version %d.%d.%d.\n", TAG, major, minor, patch);
	ASSERT_EQ(major, (uint32_t)USER_API_VERSION_MAJOR);
	ASSERT_EQ(minor, (uint32_t)USER_API_VERSION_MINOR);
	ASSERT_EQ(patch, (uint32_t)USER_API_VERSION_PATCH);
}

TEST_F(MemApiTest, test_hbmem_alloc) {
	uint32_t size = 1024 * 8; // 8k
	uint64_t flags = BACKEND_ION_CMA;
	const char * test_lable = "horizon";
	const char * lable = NULL;
	hbmem_addr_t vaddr, vaddr2;

	// test before open
	size = 0;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_EQ(vaddr, 0ULL);
	size = 1024 * 8; // 8k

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

TEST_F(MemApiTest, test_hbmem_free) {
	uint32_t size = 1024 * 8; // 8k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr;

	vaddr = 0ULL;
	hbmem_free(vaddr);

	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_free(vaddr + 1);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_free(vaddr + size);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_free(vaddr);
}

TEST_F(MemApiTest, test_hbmem_mmap) {
	uint32_t size = 1024 * 8; // 8k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	uint64_t paddr;
	hbmem_addr_t vaddr, vaddr2, vaddr3;
	uint8_t *tmp_vaddr;

	paddr = 0;
	vaddr = hbmem_mmap(paddr, size, flags);
	ASSERT_EQ(vaddr, 0ULL);
	size = 0;
	ASSERT_EQ(hbmem_mmap(paddr, size, flags), 0ULL);
	paddr = 1;
	size = 0;
	vaddr = hbmem_mmap(paddr, size, flags);
	ASSERT_EQ(vaddr, 0ULL);
	size = 1024 * 8;
	ASSERT_EQ(hbmem_mmap(paddr, size, flags), 0ULL);
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;

	// case 1
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	paddr = hbmem_phyaddr(vaddr);
	ASSERT_NE(paddr, 0ULL);

	vaddr2 = hbmem_mmap(paddr, size, flags);
	ASSERT_NE(vaddr2, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *) vaddr2;
	tmp_vaddr[0] = 55;

	hbmem_munmap(vaddr2);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	// case 2
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	paddr = hbmem_phyaddr(vaddr);
	ASSERT_NE(paddr, 0ULL);

	vaddr2 = hbmem_mmap(paddr, size, flags);
	ASSERT_NE(vaddr2, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *) vaddr2;
	tmp_vaddr[0] = 55;

	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_munmap(vaddr2);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	// case 3
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	paddr = hbmem_phyaddr(vaddr);
	ASSERT_NE(paddr, 0ULL);

	vaddr2 = hbmem_mmap(paddr, size, flags);
	ASSERT_NE(vaddr2, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *) vaddr2;
	tmp_vaddr[0] = 55;

	vaddr3 = hbmem_mmap(paddr, size, flags);
	ASSERT_NE(vaddr3, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_munmap(vaddr2);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_munmap(vaddr3);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_munmap(vaddr3);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hbmem_mmap_with_share_id) {
	uint32_t size = 1024 * 8; // 8k
	uint64_t flags = BACKEND_ION_CMA;
	int32_t share_id = 1;
	const char * lable = NULL;
	uint64_t paddr;
	hbmem_addr_t vaddr, vaddr2, vaddr3;
	uint8_t *tmp_vaddr;
	hb_mem_common_buf_t com_buf = {0, };

	paddr = 0;
	vaddr = hbmem_mmap_with_share_id(paddr, size, flags, share_id);
	ASSERT_EQ(vaddr, 0ULL);
	paddr = 1;
	size = 0;
	vaddr = hbmem_mmap_with_share_id(paddr, size, flags, share_id);
	ASSERT_EQ(vaddr, 0ULL);
	size = 1024 * 8;
	share_id = 0;
	vaddr = hbmem_mmap_with_share_id(paddr, size, flags, share_id);
	ASSERT_EQ(vaddr, 0ULL);
	flags = BACKEND_TYPE(BACKEND_ION_CARVEOUT) | MEM_CACHEABLE;

	// case 1
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr(vaddr, &com_buf), 0);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	paddr = com_buf.phys_addr;
	size = com_buf.size;
	share_id = com_buf.share_id;
	vaddr2 = hbmem_mmap_with_share_id(paddr, size, flags, share_id);
	ASSERT_NE(vaddr2, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *) vaddr2;
	tmp_vaddr[0] = 55;

	hbmem_munmap(vaddr2);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	// case 2
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr(vaddr, &com_buf), 0);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	paddr = com_buf.phys_addr;
	size = com_buf.size;
	share_id = com_buf.share_id;
	vaddr2 = hbmem_mmap_with_share_id(paddr, size, flags, share_id);
	ASSERT_NE(vaddr2, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *) vaddr2;
	tmp_vaddr[0] = 55;

	hbmem_free(vaddr);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_munmap(vaddr2);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	// case 3
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr(vaddr, &com_buf), 0);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	paddr = com_buf.phys_addr;
	size = com_buf.size;
	share_id = com_buf.share_id;
	vaddr2 = hbmem_mmap_with_share_id(paddr, size, flags, share_id);
	ASSERT_NE(vaddr2, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *) vaddr2;
	tmp_vaddr[0] = 55;

	vaddr3 = hbmem_mmap_with_share_id(paddr, size, flags, share_id);
	ASSERT_NE(vaddr3, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_munmap(vaddr2);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_munmap(vaddr3);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_munmap(vaddr3);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hbmem_munmap) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	uint64_t paddr;
	hbmem_addr_t vaddr, vaddr2;

	vaddr = 0;
	hbmem_munmap(vaddr);
	size = 1024 * 64;
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;

	// case 1
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	paddr = hbmem_phyaddr(vaddr);
	ASSERT_NE(paddr, 0ULL);

	vaddr2 = hbmem_mmap(paddr, size, flags);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_munmap(vaddr2);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_munmap(vaddr2);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hbmem_is_cacheable) {
	uint32_t size = 1024 * 8; // 8k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr;

	vaddr = 0;
	ASSERT_EQ(hbmem_is_cacheable(vaddr), -1);
	size = 1024 * 8;

	// case 1
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hbmem_is_cacheable(vaddr), 1);
	ASSERT_EQ(hbmem_is_cacheable(vaddr), 1);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hbmem_is_cacheable(vaddr), -1);

	// case 2
	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hbmem_is_cacheable(vaddr), 0);
	ASSERT_EQ(hbmem_is_cacheable(vaddr), 0);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hbmem_is_cacheable(vaddr), -1);
}

TEST_F(MemApiTest, test_hbmem_cache_invalid) {
	uint32_t size = 1024 * 8; // 8k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr;

	vaddr = 0;
	hbmem_cache_invalid(vaddr, size);
	vaddr = 1;
	size = 0;
	hbmem_cache_invalid(vaddr, size);
	size = 1024 * 8;

	// case 1
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_cache_invalid(vaddr, size);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_cache_invalid(vaddr, size);

	// case 2
	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_cache_invalid(vaddr, size);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_cache_invalid(vaddr, size);
}

TEST_F(MemApiTest, test_hbmem_cache_clean) {
	uint32_t size = 1024 * 8; // 8k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr;

	vaddr = 0;
	hbmem_cache_clean(vaddr, size);
	vaddr = 1;
	size = 0;
	hbmem_cache_clean(vaddr, size);
	size = 1024 * 8;

	// case 1
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_cache_clean(vaddr, size);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_cache_clean(vaddr, size);

	// case 2
	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_cache_clean(vaddr, size);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_cache_clean(vaddr, size);
}

TEST_F(MemApiTest, test_hbmem_phyaddr_invalid_param) {
	uint32_t size = 1024 * 8; // 8k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	uint64_t paddr = 0, paddr2 = 0;
	hbmem_addr_t vaddr;

	vaddr = 0;
	paddr = hbmem_phyaddr(vaddr);
	ASSERT_EQ(paddr, 0ULL);
	size = 1024 * 8;

	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	paddr = hbmem_phyaddr(vaddr);
	ASSERT_NE(paddr, 0ULL);
	paddr2 = hbmem_phyaddr(vaddr + 1);
	ASSERT_EQ(paddr2, paddr + 1);

	// invalid vaddr
	paddr2 = hbmem_phyaddr(vaddr - 1);
	ASSERT_NE(vaddr, 0ULL);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_cache_clean(vaddr, size);
}

TEST_F(MemApiTest, test_hbmem_phyaddr) {
	uint32_t size = 1024 * 8; // 8k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	uint64_t paddr = 0, paddr2 = 0;
	hbmem_addr_t vaddr;

	vaddr = 0;
	paddr = hbmem_phyaddr(vaddr);
	ASSERT_EQ(paddr, 0ULL);
	size = 1024 * 8;

	// case 1
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	paddr = hbmem_phyaddr(vaddr);
	ASSERT_NE(paddr, 0ULL);
	paddr2 = hbmem_phyaddr(vaddr + 1);
	ASSERT_EQ(paddr2, paddr + 1);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_cache_clean(vaddr, size);

	// case 2
	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	paddr = hbmem_phyaddr(vaddr);
	ASSERT_NE(paddr, 0ULL);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_cache_clean(vaddr, size);
}

TEST_F(MemApiTest, test_hbmem_virtaddr) {
	uint32_t size = 1024 * 8; // 8k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr, vaddr_out;

	vaddr = 0;
	vaddr_out = hbmem_virtaddr(vaddr);
	ASSERT_EQ(vaddr_out, 0ULL);
	size = 1024 * 8;

	// case 1
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	vaddr_out = hbmem_virtaddr(vaddr);
	ASSERT_EQ(vaddr_out, vaddr);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_cache_clean(vaddr, size);

	// case 2
	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	vaddr_out = hbmem_virtaddr(vaddr);
	ASSERT_EQ(vaddr_out, vaddr);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_cache_clean(vaddr, size);
}

TEST_F(MemApiTest, test_hbmem_info) {
	uint32_t size = 1024 * 8, out_size; // 8k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr, start;

	vaddr = 0;
	ASSERT_EQ(hbmem_info(vaddr, &start, &out_size), -1);
	vaddr = 1;
	ASSERT_EQ(hbmem_info(vaddr, NULL, &out_size), -1);
	ASSERT_EQ(hbmem_info(vaddr, &start, NULL), -1);
	ASSERT_EQ(hbmem_info(vaddr, NULL, NULL), -1);
	size = 1024 * 8;
	ASSERT_EQ(hbmem_info(vaddr, &start, &out_size), -1);

	// case 1
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hbmem_info(vaddr, &start, &out_size), 0);
	ASSERT_EQ(vaddr, start);
	ASSERT_EQ(size, out_size);
	ASSERT_EQ(hbmem_info(vaddr + 1, &start, &out_size), 0);
	ASSERT_EQ(size, out_size);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hbmem_info(vaddr, &start, &out_size), -1);

	// case 2
	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hbmem_info(vaddr, &start, &out_size), 0);
	ASSERT_EQ(vaddr, start);
	ASSERT_EQ(size, out_size);
	ASSERT_EQ(hbmem_info(vaddr + 1, &start, &out_size), 0);
	ASSERT_EQ(size, out_size);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hbmem_info(vaddr, &start, &out_size), -1);
}

TEST_F(MemApiTest, test_hbmem_dmacpy) {
	uint32_t size = 1024 * 8, i; // 8k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t dst_vaddr, src_vaddr;
	uint8_t *tmp_vaddr;
	uint8_t value = 55;

	dst_vaddr = 0;
	src_vaddr = 0;
	ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, size), -1);
	dst_vaddr = 0;
	src_vaddr = 1;
	ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, size), -1);
	dst_vaddr = 1;
	src_vaddr = 0;
	ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, size), -1);
	dst_vaddr = 1;
	src_vaddr = 1;
	size = 0;
	ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, size), -1);

	// case 1
	size = 1024 * 2;
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	dst_vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(dst_vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	src_vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(src_vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *)src_vaddr;
	for (i = 0; i < size; i++) {
		tmp_vaddr[i] = value;
	}
	hbmem_cache_clean(src_vaddr, size);

	ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, size + 1), -1);
	ASSERT_EQ(hbmem_dmacpy(dst_vaddr + size, src_vaddr, size), -1);
	//ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr + size, size), -1);
	ASSERT_EQ(hbmem_dmacpy(dst_vaddr - 1, src_vaddr, size), -1);
	//ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr - 1, size), -1);
	ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, size), 0);
	hbmem_cache_invalid(dst_vaddr, size);
	tmp_vaddr = (uint8_t *)dst_vaddr;
	for (i = 0; i < size; i++) {
		ASSERT_EQ(tmp_vaddr[i], value);
	}

	hbmem_free(src_vaddr);
	hbmem_free(dst_vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, size), -1);

	// case 2
	size = 1024 * 8;
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	dst_vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(dst_vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	src_vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(src_vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *)src_vaddr;
	for (i = 0; i < size; i++) {
		tmp_vaddr[i] = value;
	}
	hbmem_cache_clean(src_vaddr, size);

	ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, size + 1), -1);
	ASSERT_EQ(hbmem_dmacpy(dst_vaddr + size, src_vaddr, size), -1);
	//ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr + size, size), -1);
	ASSERT_EQ(hbmem_dmacpy(dst_vaddr - 1, src_vaddr, size), -1);
	//ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr - 1, size), -1);
	ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, size), 0);
	hbmem_cache_invalid(dst_vaddr, size);
	tmp_vaddr = (uint8_t *)dst_vaddr;
	for (i = 0; i < size; i++) {
		ASSERT_EQ(tmp_vaddr[i], value);
	}

	hbmem_free(src_vaddr);
	hbmem_free(dst_vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, size), -1);

	// case 3
	size = 1024 * 1024 * 16 + 1024;
	//size = 1024 * 1024 * 2;
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	dst_vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(dst_vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	src_vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(src_vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *)src_vaddr;
	for (i = 0; i < size; i++) {
		tmp_vaddr[i] = value;
	}
	hbmem_cache_clean(src_vaddr, size);

	ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, size + 1), -1);
	ASSERT_EQ(hbmem_dmacpy(dst_vaddr + size, src_vaddr, size), -1);
	//ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr + size, size), -1);
	ASSERT_EQ(hbmem_dmacpy(dst_vaddr - 1, src_vaddr, size), -1);
	//ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr - 1, size), -1);
	ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, size), 0);
	hbmem_cache_invalid(dst_vaddr, size);
	tmp_vaddr = (uint8_t *)dst_vaddr;
	for (i = 0; i < size; i++) {
		ASSERT_EQ(tmp_vaddr[i], value);
	}

	hbmem_free(src_vaddr);
	hbmem_free(dst_vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, size), -1);

	// case 4
	size = 1024 * 8;
	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	dst_vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(dst_vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	src_vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(src_vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *)src_vaddr;
	for (i = 0; i < size; i++) {
		tmp_vaddr[i] = value;
	}
	hbmem_cache_clean(src_vaddr, size);

	ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, size + 1), -1);
	ASSERT_EQ(hbmem_dmacpy(dst_vaddr + size, src_vaddr, size), -1);
	//ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr + size, size), -1);
	ASSERT_EQ(hbmem_dmacpy(dst_vaddr - 1, src_vaddr, size), -1);
	//ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr - 1, size), -1);
	ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, size), 0);
	hbmem_cache_invalid(dst_vaddr, size);
	tmp_vaddr = (uint8_t *)dst_vaddr;
	for (i = 0; i < size; i++) {
		ASSERT_EQ(tmp_vaddr[i], value);
	}

	hbmem_free(src_vaddr);
	hbmem_free(dst_vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, size), -1);
}

TEST_F(MemApiTest, test_hbmem_get_share_id) {
	uint32_t size = 1024 * 8; // 8k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr;
	int32_t share_id = -1;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	hb_mem_graphic_buf_t graph_buf = {0, };

	vaddr = 0;
	ASSERT_EQ(hbmem_get_share_id(vaddr, &share_id), -1);
	vaddr = 1;
	ASSERT_EQ(hbmem_get_share_id(vaddr, NULL), -1);
	ASSERT_EQ(hbmem_get_share_id(vaddr, &share_id), -1);
	size = 1024 * 8;

	// case 1
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hbmem_get_share_id(vaddr, &share_id), 0);
	ASSERT_NE(share_id, -1);
	share_id = -1;
	ASSERT_EQ(hbmem_get_share_id(vaddr + 1, &share_id), 0);
	ASSERT_NE(share_id, -1);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hbmem_get_share_id(vaddr, &share_id), -1);

	// case 2
	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hbmem_get_share_id(vaddr, &share_id), 0);
	ASSERT_NE(share_id, -1);
	share_id = -1;
	ASSERT_EQ(hbmem_get_share_id(vaddr + 1, &share_id), 0);
	ASSERT_NE(share_id, -1);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hbmem_get_share_id(vaddr, &share_id), -1);

	//graphic buffer
	flags = HB_MEM_USAGE_CPU_READ_NEVER;
	ASSERT_EQ(hb_mem_module_open(), 0);
	share_id = -1;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hbmem_get_share_id((uint64_t)graph_buf.virt_addr[0], &share_id), 0);
	ASSERT_NE(share_id, -1);
	ASSERT_EQ(hbmem_get_share_id((uint64_t)graph_buf.virt_addr[1], &share_id), 0);
	ASSERT_NE(share_id, -1);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0]), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);

	flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_module_open(), 0);
	share_id = -1;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hbmem_get_share_id((uint64_t)graph_buf.virt_addr[0], &share_id), 0);
	ASSERT_NE(share_id, -1);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0]), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
}

/************************************************************************************
**********************************manager interface**********************************
*************************************************************************************/
TEST_F(MemApiTest, test_hb_mem_get_version) {
	uint32_t major, minor, patch;

	ASSERT_EQ(hb_mem_get_version(NULL, NULL, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_version(NULL, &minor, &patch), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_version(&major, NULL, &patch), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_version(&major, &minor, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_version(&major, &minor, &patch), 0);
	printf("%s Get version %d.%d.%d.\n", TAG, major, minor, patch);
	ASSERT_EQ(major, (uint32_t)USER_API_VERSION_MAJOR);
	ASSERT_EQ(minor, (uint32_t)USER_API_VERSION_MINOR);
	ASSERT_EQ(patch, (uint32_t)USER_API_VERSION_PATCH);
}

TEST_F(MemApiTest, test_hb_mem_module_open) {
	uint64_t size = 64 * 1024;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// check reopen operation
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_GE(com_buf.fd, 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//reopen test
	ASSERT_EQ(hb_mem_module_open(), 0);

	// check reopen operation
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_GE(com_buf.fd, 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_module_close) {
	uint64_t size = 64 * 1024;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	// test before open
	ASSERT_EQ(hb_mem_module_close(), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	// test reclose
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_EQ(hb_mem_module_close(), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test resouce cleanup
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	printf("%s Get fd %d.\n", TAG, com_buf.fd);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	ASSERT_EQ(com_buf.fd, info.fd);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	printf("%s Get info.\n", TAG);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test open module again
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Get info2.\n", TAG);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//reopen test
	ASSERT_EQ(hb_mem_module_close(), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	// test reclose
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_EQ(hb_mem_module_close(), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test resouce cleanup
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	printf("%s Get fd %d.\n", TAG, com_buf.fd);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	ASSERT_EQ(com_buf.fd, info.fd);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	printf("%s Get info.\n", TAG);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test open module again
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Get info2.\n", TAG);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

/* TEST_F(MemApiTest, test_hb_mem_check_version) {
	ASSERT_EQ(hb_mem_check_version(), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_check_version(), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_EQ(hb_mem_check_version(), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//reopen test
	ASSERT_EQ(hb_mem_check_version(), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_check_version(), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_EQ(hb_mem_check_version(), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}*/

/************************************************************************************
**********************************memory alloc interface*****************************
*************************************************************************************/

TEST_F(MemApiTest, test_hb_mem_alloc_com_buf_invalid_parameter) {
	uint64_t size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	// test before open
	size = 0;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	size = 1024 * 64; // 64k
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// test output informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_GE(com_buf.fd, 0);
	ASSERT_GT(com_buf.share_id, 0);
	ASSERT_EQ(com_buf.flags, flags);
	ASSERT_EQ(com_buf.size, size);
	ASSERT_NE(com_buf.virt_addr, nullptr);
	ASSERT_GT(com_buf.phys_addr, 0ULL);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test allocation failure
#ifdef HOBOT_J6P
	size = 1024 * 1024 * 4; // 4M
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
#endif

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//reopen test
	size = 0;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	size = 1024 * 64; // 64k
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// test output informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_GE(com_buf.fd, 0);
	ASSERT_GT(com_buf.share_id, 0);
	ASSERT_EQ(com_buf.flags, flags);
	ASSERT_EQ(com_buf.size, size);
	ASSERT_NE(com_buf.virt_addr, nullptr);
	ASSERT_GT(com_buf.phys_addr, 0ULL);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	//test for size = 2M
	size = 2 * 1024 * 1024;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_GE(com_buf.fd, 0);
	ASSERT_GT(com_buf.share_id, 0);
	ASSERT_EQ(com_buf.flags, flags);
	ASSERT_EQ(com_buf.size, size);
	ASSERT_NE(com_buf.virt_addr, nullptr);
	ASSERT_GT(com_buf.phys_addr, 0ULL);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	//test for size = 8M
	size = 2 * 1024 * 1024;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_GE(com_buf.fd, 0);
	ASSERT_GT(com_buf.share_id, 0);
	ASSERT_EQ(com_buf.flags, flags);
	ASSERT_EQ(com_buf.size, size);
	ASSERT_NE(com_buf.virt_addr, nullptr);
	ASSERT_GT(com_buf.phys_addr, 0ULL);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test allocation failure
#ifdef HOBOT_J6P
	size = 1024 * 1024 * 4; // 4M
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
#endif

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

}

TEST_F(MemApiTest, test_hb_mem_alloc_com_buf_heap_flag) {
	uint64_t size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t com_buf2 = {0, };
	hb_mem_common_buf_t info = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test dma heap type
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_HEAP_DMA;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf2), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf2.fd, &info), 0);
	compare_get_common_buf(&com_buf2, &info);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf2.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test carevout heap type
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_HEAP_RESERVED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	// test sram heap type
#ifdef HOBOT_J6P
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
#endif

	// test carevout 2 heap type
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	// test default heap type
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_MASK;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_HEAP_DMA;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf2), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf2.fd, &info), 0);
	compare_get_common_buf(&com_buf2, &info);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf2.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test carevout heap type
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_HEAP_RESERVED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	// test sram heap type
#ifdef HOBOT_J6P
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
#endif

	// test carevout 2 heap type
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	// test default heap type
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_MASK;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_alloc_com_buf_initialized_flag) {
	uint64_t i, j, size = 1024 * 40, read_size = size/100, final = 0; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };
	uint8_t tmp = 55;

	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);

		// test initialized flag
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MAP_INITIALIZED;
		// here we should allocate more than one page size 4k, or the cma will initialize it to zero after free
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		for (j = 0; j < read_size; j++) {
			ASSERT_EQ(com_buf.virt_addr[j], '\0');
			com_buf.virt_addr[j] = tmp;
		}
		printf("%s start address %p.\n", TAG, com_buf.virt_addr);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

		// test uinitialized flag
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MAP_UNINITIALIZED;
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		final = 0;
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		for (j = 0; j < read_size; j++) {
			final += com_buf.virt_addr[j];
		}
		EXPECT_NE(final, '\0');
		printf("%s final 0x%lx start address %p.\n", TAG, final, com_buf.virt_addr);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);

		// test initialized flag
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MAP_INITIALIZED;
		// here we should allocate more than one page size 4k, or the cma will initialize it to zero after free
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		for (j = 0; j < read_size; j++) {
			ASSERT_EQ(com_buf.virt_addr[j], '\0');
			com_buf.virt_addr[j] = tmp;
		}
		printf("%s start address %p.\n", TAG, com_buf.virt_addr);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

		// test uinitialized flag
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MAP_UNINITIALIZED;
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		final = 0;
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		for (j = 0; j < read_size; j++) {
			final += com_buf.virt_addr[j];
		}
		EXPECT_NE(final, '\0');
		printf("%s final 0x%lx start address %p.\n", TAG, final, com_buf.virt_addr);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_alloc_com_buf_cache_flag) {
	uint64_t i, size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);
		// test uncached mem, we should do this with some hardware ip
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN ; // uncached memory
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

		// test cached mem, we should do this with some hardware ip
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED; // cached memory
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);
		// test uncached mem, we should do this with some hardware ip
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN ; // uncached memory
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

		// test cached mem, we should do this with some hardware ip
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED; // cached memory
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_alloc_com_buf_read_write_flag) {
	uint64_t i, size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };
	uint8_t tmp;

	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);
		// test read flag
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN;
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		tmp = 55;
		// we should enable below code if asan is off
		//com_buf.virt_addr[0] = tmp;
		//ASSERT_NE(com_buf.virt_addr[0], tmp);
		printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

		// test write, notice on arm platform PROT_WRITE implies PROT_READ.
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		// we should enable below code if asan is off
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		com_buf.virt_addr[0] = 5;
		printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		tmp = 55;
		com_buf.virt_addr[0] = tmp;
		ASSERT_EQ(com_buf.virt_addr[0], tmp);
		printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

		// test read and write, notice on arm platform PROT_WRITE implies PROT_READ.
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		// we should enable below code if asan is off
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		com_buf.virt_addr[0] = 5;
		printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		tmp = 55;
		com_buf.virt_addr[0] = tmp;
		ASSERT_EQ(com_buf.virt_addr[0], tmp);
		printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

		// test non
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_NEVER;
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		// we should enable below code if asan is off
		//com_buf.virt_addr[0] = 5;
		//printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		//tmp = 55;
		//com_buf.virt_addr[0] = tmp;
		//ASSERT_NE(com_buf.virt_addr[0], tmp);
		//printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);
		// test read flag
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN;
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		tmp = 55;
		// we should enable below code if asan is off
		//com_buf.virt_addr[0] = tmp;
		//ASSERT_NE(com_buf.virt_addr[0], tmp);
		printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

		// test write, notice on arm platform PROT_WRITE implies PROT_READ.
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		// we should enable below code if asan is off
		com_buf.virt_addr[0] = 5;
		printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		tmp = 55;
		com_buf.virt_addr[0] = tmp;
		ASSERT_EQ(com_buf.virt_addr[0], tmp);
		printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

		// test read and write, notice on arm platform PROT_WRITE implies PROT_READ.
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		// we should enable below code if asan is off
		com_buf.virt_addr[0] = 5;
		printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		tmp = 55;
		com_buf.virt_addr[0] = tmp;
		ASSERT_EQ(com_buf.virt_addr[0], tmp);
		printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

		// test non
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_NEVER;
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		// we should enable below code if asan is off
		//com_buf.virt_addr[0] = 5;
		//printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		//tmp = 55;
		//com_buf.virt_addr[0] = tmp;
		//ASSERT_NE(com_buf.virt_addr[0], tmp);
		//printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_alloc_com_buf_hw_flag) {
	uint64_t i, j;
	uint64_t size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		for (j = 0; j < sizeof(avail_hw_flag)/sizeof(avail_hw_flag[0]); j++) {
			printf("%s [%d:%d] Test heap 0x%lx and hw flag 0x%lx.\n",
				TAG, getpid(), getppid(), avail_heap_flag[i], avail_hw_flag[j]);
			flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
				HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED |
				avail_hw_flag[j];
			ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
			ASSERT_EQ(do_check_hw_memory_sys_commond(flags & HB_MEM_USAGE_PRIV_MASK, com_buf.flags & HB_MEM_USAGE_HW_MASK), 0);
			ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		}
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		for (j = 0; j < sizeof(avail_hw_flag)/sizeof(avail_hw_flag[0]); j++) {
			printf("%s [%d:%d] Test heap 0x%lx and hw flag 0x%lx.\n",
				TAG, getpid(), getppid(), avail_heap_flag[i], avail_hw_flag[j]);
			flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
				HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED |
				avail_hw_flag[j];
			ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
			ASSERT_EQ(do_check_hw_memory_sys_commond(flags & HB_MEM_USAGE_PRIV_MASK, com_buf.flags & HB_MEM_USAGE_HW_MASK), 0);
			ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		}
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_alloc_com_buf_contigious_flag) {
	uint64_t i;
	uint64_t size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n", TAG, getpid(), getppid(), avail_heap_flag[i]);
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED |
			HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		ASSERT_NE((com_buf.flags & HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n", TAG, getpid(), getppid(), avail_heap_flag[i]);
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED |
			HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		ASSERT_NE((com_buf.flags & HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_get_com_buf) {
	uint64_t size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t fd;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };
	hb_mem_graphic_buf_t graph_info = {0, };

	// test before open
	fd = -1;
	ASSERT_EQ(hb_mem_get_com_buf(fd, &info), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	ASSERT_EQ(hb_mem_get_com_buf(fd, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_com_buf(fd, &info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_com_buf(fd, &info), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test output informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	ASSERT_EQ(com_buf.fd, info.fd);
	ASSERT_GT(com_buf.share_id, 0);
	ASSERT_EQ(com_buf.flags, info.flags);
	ASSERT_EQ(com_buf.size, info.size);
	ASSERT_EQ(com_buf.virt_addr, info.virt_addr);
	ASSERT_EQ(com_buf.phys_addr, info.phys_addr);
	ASSERT_EQ(hb_mem_get_graph_buf(com_buf.fd, &graph_info), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test open module again
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	fd = -1;
	ASSERT_EQ(hb_mem_get_com_buf(fd, &info), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	ASSERT_EQ(hb_mem_get_com_buf(fd, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_com_buf(fd, &info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_com_buf(fd, &info), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test output informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	ASSERT_EQ(com_buf.fd, info.fd);
	ASSERT_GT(com_buf.share_id, 0);
	ASSERT_EQ(com_buf.flags, info.flags);
	ASSERT_EQ(com_buf.size, info.size);
	ASSERT_EQ(com_buf.virt_addr, info.virt_addr);
	ASSERT_EQ(com_buf.phys_addr, info.phys_addr);
	ASSERT_EQ(hb_mem_get_graph_buf(com_buf.fd, &graph_info), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test open module again
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

//todo: reopen
TEST_F(MemApiTest, test_hb_mem_alloc_graph_buf_invalid_parameter) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	hb_mem_common_buf_t com_info = {0, };
	int32_t planes;
	size_t luma_size, chroma_size, total_size;

	// test before open
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	w = -1;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	w = 1920;
	h = -1;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	h = 1080;
	format = MEM_PIX_FMT_NONE;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	format = MEM_PIX_FMT_TOTAL;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	format = MEM_PIX_FMT_NV12;
	stride = w - 1;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	stride = -1;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	stride = 0;
	vstride = h - 1;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	vstride = -1;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	vstride = 0;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, NULL),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// open module
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test output informations
	w = 1280;
	h = 720;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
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
	for (int j = 0; j < graph_buf.plane_cnt; j++) {
		ASSERT_GE(graph_buf.fd[j], 0);
		ASSERT_GT(graph_buf.share_id[j], 0);
		ASSERT_EQ(graph_buf.size[j], (j == 0) ? luma_size : chroma_size);
		ASSERT_GT(graph_buf.virt_addr[j], (uint8_t *)0);
		ASSERT_GT(graph_buf.phys_addr[j], 0ULL);
	}
	printf("%s Get luma size %lu, chroma size %lu.\n", TAG, luma_size, chroma_size);
	for (int j = 0; j < graph_buf.plane_cnt; j++) {
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[j], &info), 0);
		compare_get_graphic_buf(&graph_buf, &info, info.plane_cnt);
		ASSERT_EQ(hb_mem_get_com_buf(graph_buf.fd[0], &com_info), (int32_t)HB_MEM_ERR_INVALID_FD);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test allocation failure
#ifdef HOBOT_J6P
	w = 1920;
	h = 1080;
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
#endif

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	w = -1;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	w = 1920;
	h = -1;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	h = 1080;
	format = MEM_PIX_FMT_NONE;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	format = MEM_PIX_FMT_TOTAL;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	format = MEM_PIX_FMT_NV12;
	stride = w - 1;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	stride = -1;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	stride = 0;
	vstride = h - 1;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	vstride = -1;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	vstride = 0;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, NULL),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// open module
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test output informations
	w = 1280;
	h = 720;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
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
	for (int j = 0; j < graph_buf.plane_cnt; j++) {
		ASSERT_GE(graph_buf.fd[j], 0);
		ASSERT_GT(graph_buf.share_id[j], 0);
		ASSERT_EQ(graph_buf.size[j], (j == 0) ? luma_size : chroma_size);
		ASSERT_GT(graph_buf.virt_addr[j], (uint8_t *)0);
		ASSERT_GT(graph_buf.phys_addr[j], 0ULL);
	}
	printf("%s Get luma size %lu, chroma size %lu.\n", TAG, luma_size, chroma_size);
	for (int j = 0; j < graph_buf.plane_cnt; j++) {
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[j], &info), 0);
		compare_get_graphic_buf(&graph_buf, &info, info.plane_cnt);
		ASSERT_EQ(hb_mem_get_com_buf(graph_buf.fd[0], &com_info), (int32_t)HB_MEM_ERR_INVALID_FD);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test allocation failure
#ifdef HOBOT_J6P
	w = 1920;
	h = 1080;
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
#endif

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_alloc_graph_buf_heap_flag) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t graph_buf2 = {0, };
	hb_mem_graphic_buf_t info = {0, };

	// open module
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test DMA heap type
	flags = HB_MEM_USAGE_PRIV_HEAP_DMA;
	printf("%s Allocate from dma.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf2),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf2.fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf2.fd[0]), 0);

	// test Carveout heap type
	flags = HB_MEM_USAGE_PRIV_HEAP_RESERVED;
	printf("%s Allocate from reserved.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

	// test heap type
#ifdef HOBOT_J6P
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	printf("%s Allocate from sram.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
#endif

	// test heap type
	flags = HB_MEM_USAGE_PRIV_MASK;
	printf("%s Allocate from none.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test DMA heap type
	flags = HB_MEM_USAGE_PRIV_HEAP_DMA;
	printf("%s Allocate from dma.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf2),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf2.fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf2.fd[0]), 0);

	// test Carveout heap type
	flags = HB_MEM_USAGE_PRIV_HEAP_RESERVED;
	printf("%s Allocate from reserved.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

	// test heap type
#ifdef HOBOT_J6P
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	printf("%s Allocate from sram.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
#endif

	// test heap type
	flags = HB_MEM_USAGE_PRIV_MASK;
	printf("%s Allocate from none.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_alloc_graph_buf_initialized_flag) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	uint64_t final = 0, i;
	int32_t j, k, check_size = 40;
	uint8_t tmp = 55;

	// open module
	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);

		// test initialized flag
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MAP_INITIALIZED;
		printf("%s Allocate with initialized flag.\n", TAG);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (j = 0; j < graph_buf.plane_cnt; j++) {
			ASSERT_NE((uint64_t)graph_buf.virt_addr[j], 0UL);
			if (graph_buf.virt_addr[j] == NULL) {
				return;
			}
			for (k = 0; k < check_size; k++) {
				ASSERT_EQ(graph_buf.virt_addr[j][k], '\0');
				graph_buf.virt_addr[j][k] = tmp;
			}
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

		// test uinitialized flag
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MAP_UNINITIALIZED;
		printf("%s Allocate with uninitialized flag.\n", TAG);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (j = 0; j < graph_buf.plane_cnt; j++) {
			final = 0;
			ASSERT_NE((uint64_t)graph_buf.virt_addr[j], 0UL);
			if (graph_buf.virt_addr[j] == NULL) {
				return;
			}
			for (k = 0; k < check_size; k++) {
				final += graph_buf.virt_addr[j][k];
			}
			EXPECT_NE(final, '\0');
			printf("%s final 0x%lx(j=%d, k=%d).\n", TAG, final, j, k);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);

		// test initialized flag
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MAP_INITIALIZED;
		printf("%s Allocate with initialized flag.\n", TAG);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (j = 0; j < graph_buf.plane_cnt; j++) {
			ASSERT_NE((uint64_t)graph_buf.virt_addr[j], 0UL);
			if (graph_buf.virt_addr[j] == NULL) {
				return;
			}
			for (k = 0; k < check_size; k++) {
				ASSERT_EQ(graph_buf.virt_addr[j][k], '\0');
				graph_buf.virt_addr[j][k] = tmp;
			}
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

		// test uinitialized flag
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MAP_UNINITIALIZED;
		printf("%s Allocate with uninitialized flag.\n", TAG);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (j = 0; j < graph_buf.plane_cnt; j++) {
			final = 0;
			ASSERT_NE((uint64_t)graph_buf.virt_addr[j], 0UL);
			if (graph_buf.virt_addr[j] == NULL) {
				return;
			}
			for (k = 0; k < check_size; k++) {
				final += graph_buf.virt_addr[j][k];
			}
			EXPECT_NE(final, '\0');
			printf("%s final 0x%lx(j=%d, k=%d).\n", TAG, final, j, k);
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_alloc_graph_buf_cache_flag) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	uint64_t i;

	// open module
	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);

		// test cached, we should do this with some hardware ip
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED; // cached memory
		printf("%s Allocate with cached flag.\n", TAG);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

		// test uncached, we should do this with some hardware ip
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN; // uncached memory
		printf("%s Allocate with uncached flag.\n", TAG);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	
	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);

		// test cached, we should do this with some hardware ip
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED; // cached memory
		printf("%s Allocate with cached flag.\n", TAG);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

		// test uncached, we should do this with some hardware ip
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN; // uncached memory
		printf("%s Allocate with uncached flag.\n", TAG);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_alloc_graph_buf_read_write_flag) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	uint64_t i;
	int32_t j;
	uint8_t tmp = 55;

	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%ld] Test heap 0x%lx.\n",
			TAG, getpid(), gettid(), avail_heap_flag[i]);
		// test read flag
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN;
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		for (j = 0; j < graph_buf.plane_cnt; j++) {
			//printf("%s Read value %d.\n", TAG, graph_buf.virt_addr[j][0]);
			// we should enable below code if asan is off
			//graph_buf.virt_addr[j][0] = tmp;
			//ASSERT_NE(graph_buf.virt_addr[j][0], tmp);
			//printf("%s Read value %d after write.\n", TAG, graph_buf.virt_addr[j][0]);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

		// test write, notice on arm platform PROT_WRITE implies PROT_READ.
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		for (j = 0; j < graph_buf.plane_cnt; j++) {
			// we should enable below code if asan is off
			ASSERT_NE((uint64_t)graph_buf.virt_addr[j], 0UL);
			if (graph_buf.virt_addr[j] == NULL) {
				return;
			}
			graph_buf.virt_addr[j][0] = 5;
			printf("%s Read value[%d] %d.\n", TAG, j, graph_buf.virt_addr[j][0]);
			tmp = 55;
			graph_buf.virt_addr[j][0] = tmp;
			ASSERT_EQ(graph_buf.virt_addr[j][0], tmp);
			printf("%s Read value[%d] %d after write.\n", TAG, j, graph_buf.virt_addr[j][0]);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

		// test read and write, notice on arm platform PROT_WRITE implies PROT_READ.
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN;
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		for (j = 0; j < graph_buf.plane_cnt; j++) {
			// we should enable below code if asan is off
			ASSERT_NE((uint64_t)graph_buf.virt_addr[j], 0UL);
			if (graph_buf.virt_addr[j] == NULL) {
				return;
			}
			graph_buf.virt_addr[j][0] = 5;
			printf("%s Read value[%d] %d.\n", TAG, j, graph_buf.virt_addr[j][0]);
			tmp = 55;
			graph_buf.virt_addr[j][0] = tmp;
			ASSERT_EQ(graph_buf.virt_addr[j][0], tmp);
			printf("%s Read value[%d] %d after write.\n", TAG, j, graph_buf.virt_addr[j][0]);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

		// test non
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_NEVER;
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		for (j = 0; j < graph_buf.plane_cnt; j++) {
			// we should enable below code if asan is off
			/*graph_buf.virt_addr[j][0] = 5;
			printf("%s Read value %d.\n", TAG, graph_buf.virt_addr[j][0]);
			tmp = 55;
			graph_buf.virt_addr[j][0] = tmp;
			ASSERT_NE(graph_buf.virt_addr[j][0], tmp);
			printf("%s Read value %d after write.\n", TAG, graph_buf.virt_addr[j][0]);*/
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%ld] Test heap 0x%lx.\n",
			TAG, getpid(), gettid(), avail_heap_flag[i]);
		// test read flag
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN;
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		for (j = 0; j < graph_buf.plane_cnt; j++) {
			//printf("%s Read value %d.\n", TAG, graph_buf.virt_addr[j][0]);
			// we should enable below code if asan is off
			//graph_buf.virt_addr[j][0] = tmp;
			//ASSERT_NE(graph_buf.virt_addr[j][0], tmp);
			//printf("%s Read value %d after write.\n", TAG, graph_buf.virt_addr[j][0]);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

		// test write, notice on arm platform PROT_WRITE implies PROT_READ.
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		for (j = 0; j < graph_buf.plane_cnt; j++) {
			// we should enable below code if asan is off
			ASSERT_NE((uint64_t)graph_buf.virt_addr[j], 0UL);
			if (graph_buf.virt_addr[j] == NULL) {
				return;
			}
			graph_buf.virt_addr[j][0] = 5;
			printf("%s Read value[%d] %d.\n", TAG, j, graph_buf.virt_addr[j][0]);
			tmp = 55;
			graph_buf.virt_addr[j][0] = tmp;
			ASSERT_EQ(graph_buf.virt_addr[j][0], tmp);
			printf("%s Read value[%d] %d after write.\n", TAG, j, graph_buf.virt_addr[j][0]);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

		// test read and write, notice on arm platform PROT_WRITE implies PROT_READ.
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN;
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		for (j = 0; j < graph_buf.plane_cnt; j++) {
			// we should enable below code if asan is off
			ASSERT_NE((uint64_t)graph_buf.virt_addr[j], 0UL);
			if (graph_buf.virt_addr[j] == NULL) {
				return;
			}
			graph_buf.virt_addr[j][0] = 5;
			printf("%s Read value[%d] %d.\n", TAG, j, graph_buf.virt_addr[j][0]);
			tmp = 55;
			graph_buf.virt_addr[j][0] = tmp;
			ASSERT_EQ(graph_buf.virt_addr[j][0], tmp);
			printf("%s Read value[%d] %d after write.\n", TAG, j, graph_buf.virt_addr[j][0]);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

		// test non
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_NEVER;
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		for (j = 0; j < graph_buf.plane_cnt; j++) {
			// we should enable below code if asan is off
			/*graph_buf.virt_addr[j][0] = 5;
			printf("%s Read value %d.\n", TAG, graph_buf.virt_addr[j][0]);
			tmp = 55;
			graph_buf.virt_addr[j][0] = tmp;
			ASSERT_NE(graph_buf.virt_addr[j][0], tmp);
			printf("%s Read value %d after write.\n", TAG, graph_buf.virt_addr[j][0]);*/
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_alloc_graph_buf_hw_flag) {
	uint64_t i, j;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		for (j = 0; j < sizeof(avail_hw_flag)/sizeof(avail_hw_flag[0]); j++) {
			printf("%s [%d:%ld] Test heap 0x%lx and hw flag 0x%lx.\n",
				TAG, getpid(), gettid(), avail_heap_flag[i], avail_hw_flag[j]);
			flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
				HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED |
				avail_hw_flag[j];
			ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
				(int32_t)0);
			ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
			ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		}
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	
	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		for (j = 0; j < sizeof(avail_hw_flag)/sizeof(avail_hw_flag[0]); j++) {
			printf("%s [%d:%ld] Test heap 0x%lx and hw flag 0x%lx.\n",
				TAG, getpid(), gettid(), avail_heap_flag[i], avail_hw_flag[j]);
			flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
				HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED |
				avail_hw_flag[j];
			ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
				(int32_t)0);
			ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
			ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		}
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_alloc_graph_com_buf_format) {
	int32_t w = 1920, h = 1080, stride = 0, vstride = 0;
	int32_t input_format;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	int32_t planes;
	size_t luma_size, chroma_size, total_size, size;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test yuv format
	flags = HB_MEM_USAGE_PRIV_HEAP_DMA;
	input_format = (int32_t)MEM_PIX_FMT_NONE;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, input_format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	input_format = (int32_t)MEM_PIX_FMT_TOTAL;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, input_format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);

	for (input_format = MEM_PIX_FMT_YUV420P; input_format <= MEM_PIX_FMT_YUV400; input_format++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, input_format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(get_ycbcr_info(w, h, input_format, stride, vstride, &planes,
			&luma_size, &chroma_size, &total_size), 0);
		ASSERT_EQ(graph_buf.plane_cnt, planes);
		ASSERT_EQ(graph_buf.format, input_format);
		ASSERT_EQ(graph_buf.width, w);
		ASSERT_EQ(graph_buf.height, h);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.vstride, vstride);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.flags, flags);
		for (int j = 0; j < graph_buf.plane_cnt; j++) {
			ASSERT_GE(graph_buf.fd[j], 0);
			ASSERT_GT(graph_buf.share_id[j], 0);
			ASSERT_EQ(graph_buf.size[j], (j == 0) ? luma_size : chroma_size);
			ASSERT_GT(graph_buf.virt_addr[j], (uint8_t *)0);
			ASSERT_GT(graph_buf.phys_addr[j], 0ULL);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		printf("%s Get planes %d luma size %lu, chroma size %lu for format %d.\n",
			TAG, planes, luma_size, chroma_size, input_format);
	}

	// test rgb format
	for (input_format = MEM_PIX_FMT_RGB565; input_format <= MEM_PIX_FMT_BGRA; input_format++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, input_format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(get_rgb_info(w, h, input_format, stride, vstride, &planes, &size), 0);
		ASSERT_EQ(graph_buf.plane_cnt, planes);
		ASSERT_EQ(graph_buf.format, input_format);
		ASSERT_EQ(graph_buf.width, w);
		ASSERT_EQ(graph_buf.height, h);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.vstride, vstride);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.flags, flags);
		for (int j = 0; j < graph_buf.plane_cnt; j++) {
			ASSERT_GE(graph_buf.fd[j], 0);
			ASSERT_GT(graph_buf.share_id[j], 0);
			ASSERT_EQ(graph_buf.size[j], size);
			ASSERT_GT(graph_buf.virt_addr[j], (uint8_t *)0);
			ASSERT_GT(graph_buf.phys_addr[j], 0ULL);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		printf("%s Get planes %d size %lu for format %d.\n",
			TAG, planes, size, input_format);
	}

	for (input_format = MEM_PIX_FMT_RAW8; input_format <= MEM_PIX_FMT_RAW24; input_format++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, input_format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(get_raw_info(w, h, input_format, stride, vstride, &planes, &size), 0);
		ASSERT_EQ(graph_buf.plane_cnt, planes);
		ASSERT_EQ(graph_buf.format, input_format);
		ASSERT_EQ(graph_buf.width, w);
		ASSERT_EQ(graph_buf.height, h);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.vstride, vstride);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.flags, flags);
		for (int j = 0; j < graph_buf.plane_cnt; j++) {
			ASSERT_GE(graph_buf.fd[j], 0);
			ASSERT_GT(graph_buf.share_id[j], 0);
			ASSERT_EQ(graph_buf.size[j], size);
			ASSERT_GT(graph_buf.virt_addr[j], (uint8_t *)0);
			ASSERT_GT(graph_buf.phys_addr[j], 0ULL);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		printf("%s Get planes %d size %lu for format %d.\n",
			TAG, planes, size, input_format);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test yuv format
	flags = HB_MEM_USAGE_PRIV_HEAP_DMA;
	input_format = (int32_t)MEM_PIX_FMT_NONE;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, input_format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	input_format = (int32_t)MEM_PIX_FMT_TOTAL;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, input_format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	for (input_format = MEM_PIX_FMT_YUV420P; input_format <= MEM_PIX_FMT_YUV400; input_format++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, input_format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(get_ycbcr_info(w, h, input_format, stride, vstride, &planes,
			&luma_size, &chroma_size, &total_size), 0);
		ASSERT_EQ(graph_buf.plane_cnt, planes);
		ASSERT_EQ(graph_buf.format, input_format);
		ASSERT_EQ(graph_buf.width, w);
		ASSERT_EQ(graph_buf.height, h);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.vstride, vstride);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.flags, flags);
		for (int j = 0; j < graph_buf.plane_cnt; j++) {
			ASSERT_GE(graph_buf.fd[j], 0);
			ASSERT_GT(graph_buf.share_id[j], 0);
			ASSERT_EQ(graph_buf.size[j], (j == 0) ? luma_size : chroma_size);
			ASSERT_GT(graph_buf.virt_addr[j], (uint8_t *)0);
			ASSERT_GT(graph_buf.phys_addr[j], 0ULL);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		printf("%s Get planes %d luma size %lu, chroma size %lu for format %d.\n",
			TAG, planes, luma_size, chroma_size, input_format);
	}

	// test rgb format
	for (input_format = MEM_PIX_FMT_RGB565; input_format <= MEM_PIX_FMT_BGRA; input_format++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, input_format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(get_rgb_info(w, h, input_format, stride, vstride, &planes, &size), 0);
		ASSERT_EQ(graph_buf.plane_cnt, planes);
		ASSERT_EQ(graph_buf.format, input_format);
		ASSERT_EQ(graph_buf.width, w);
		ASSERT_EQ(graph_buf.height, h);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.vstride, vstride);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.flags, flags);
		for (int j = 0; j < graph_buf.plane_cnt; j++) {
			ASSERT_GE(graph_buf.fd[j], 0);
			ASSERT_GT(graph_buf.share_id[j], 0);
			ASSERT_EQ(graph_buf.size[j], size);
			ASSERT_GT(graph_buf.virt_addr[j], (uint8_t *)0);
			ASSERT_GT(graph_buf.phys_addr[j], 0ULL);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		printf("%s Get planes %d size %lu for format %d.\n",
			TAG, planes, size, input_format);
	}

	for (input_format = MEM_PIX_FMT_RAW8; input_format <= MEM_PIX_FMT_RAW24; input_format++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, input_format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(get_raw_info(w, h, input_format, stride, vstride, &planes, &size), 0);
		ASSERT_EQ(graph_buf.plane_cnt, planes);
		ASSERT_EQ(graph_buf.format, input_format);
		ASSERT_EQ(graph_buf.width, w);
		ASSERT_EQ(graph_buf.height, h);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.vstride, vstride);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.flags, flags);
		for (int j = 0; j < graph_buf.plane_cnt; j++) {
			ASSERT_GE(graph_buf.fd[j], 0);
			ASSERT_GT(graph_buf.share_id[j], 0);
			ASSERT_EQ(graph_buf.size[j], size);
			ASSERT_GT(graph_buf.virt_addr[j], (uint8_t *)0);
			ASSERT_GT(graph_buf.phys_addr[j], 0ULL);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		printf("%s Get planes %d size %lu for format %d.\n",
			TAG, planes, size, input_format);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

/* TEST_F(MemApiTest, test_hb_mem_alloc_graph_com_buf_stride) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	int32_t planes;
	size_t luma_size = 0, chroma_size = 0, total_size = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test yuv format
	for (format = MEM_PIX_FMT_RGB565; format <= MEM_PIX_FMT_RAW24; format++) {
		printf("%s [%d:%ld] Start Test format %d.\n", TAG, getpid(), gettid(), format);
		stride = 0;
		vstride = 0;
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		if ((format >= MEM_PIX_FMT_YUV420P) && (format <= MEM_PIX_FMT_YUV400)) {
			ASSERT_EQ(get_ycbcr_info(w, h, format, stride, vstride, &planes,
				&luma_size, &chroma_size, &total_size), 0);
		} else if ((format >= MEM_PIX_FMT_RGB565) && (format <= MEM_PIX_FMT_NV21)){
			ASSERT_EQ(get_rgb_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		} else {
			ASSERT_EQ(get_raw_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		}
		ASSERT_EQ(graph_buf.plane_cnt, planes);
		ASSERT_EQ(graph_buf.format, format);
		ASSERT_EQ(graph_buf.width, w);
		ASSERT_EQ(graph_buf.height, h);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.vstride, vstride);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.flags, flags);
		for (int j = 0; j < graph_buf.plane_cnt; j++) {
			ASSERT_GE(graph_buf.fd[j], 0);
			ASSERT_GT(graph_buf.share_id[j], 0);
			ASSERT_EQ(graph_buf.size[j], (j == 0) ? luma_size : chroma_size);
			ASSERT_GT(graph_buf.virt_addr[j], (uint8_t *)0);
			ASSERT_GT(graph_buf.phys_addr[j], 0ULL);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		printf("%s Get planes %d luma size %lu, chroma size %lu for format %d stride %d vstride %d.\n",
			TAG, planes, luma_size, chroma_size, format, stride, vstride);

		// stride = w+8; vstride = h+16
		stride = w + 8;
		vstride = h + 16;
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		if ((format >= MEM_PIX_FMT_YUV420P) && (format <= MEM_PIX_FMT_YUV400)) {
			ASSERT_EQ(get_ycbcr_info(w, h, format, stride, vstride, &planes,
				&luma_size, &chroma_size, &total_size), 0);
		} else if ((format >= MEM_PIX_FMT_RGB565) && (format <= MEM_PIX_FMT_NV21)){
			ASSERT_EQ(get_rgb_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		} else {
			ASSERT_EQ(get_raw_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		}
		ASSERT_EQ(graph_buf.plane_cnt, planes);
		ASSERT_EQ(graph_buf.format, format);
		ASSERT_EQ(graph_buf.width, w);
		ASSERT_EQ(graph_buf.height, h);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.vstride, vstride);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.flags, flags);
		for (int j = 0; j < graph_buf.plane_cnt; j++) {
			ASSERT_GE(graph_buf.fd[j], 0);
			ASSERT_GT(graph_buf.share_id[j], 0);
			ASSERT_EQ(graph_buf.size[j], (j == 0) ? luma_size : chroma_size);
			ASSERT_GT(graph_buf.virt_addr[j], (uint8_t *)0);
			ASSERT_GT(graph_buf.phys_addr[j], 0ULL);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		printf("%s Get planes %d luma size %lu, chroma size %lu for format %d stride %d vstride %d.\n",
			TAG, planes, luma_size, chroma_size, format, stride, vstride);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test yuv format
	for (format = MEM_PIX_FMT_RGB565; format <= MEM_PIX_FMT_RAW24; format++) {
		printf("%s [%d:%ld] Start Test format %d.\n", TAG, getpid(), gettid(), format);
		stride = 0;
		vstride = 0;
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		if ((format >= MEM_PIX_FMT_YUV420P) && (format <= MEM_PIX_FMT_YUV400)) {
			ASSERT_EQ(get_ycbcr_info(w, h, format, stride, vstride, &planes,
				&luma_size, &chroma_size, &total_size), 0);
		} else if ((format >= MEM_PIX_FMT_RGB565) && (format <= MEM_PIX_FMT_NV21)){
			ASSERT_EQ(get_rgb_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		} else {
			ASSERT_EQ(get_raw_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		}
		ASSERT_EQ(graph_buf.plane_cnt, planes);
		ASSERT_EQ(graph_buf.format, format);
		ASSERT_EQ(graph_buf.width, w);
		ASSERT_EQ(graph_buf.height, h);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.vstride, vstride);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.flags, flags);
		for (int j = 0; j < graph_buf.plane_cnt; j++) {
			ASSERT_GE(graph_buf.fd[j], 0);
			ASSERT_GT(graph_buf.share_id[j], 0);
			ASSERT_EQ(graph_buf.size[j], (j == 0) ? luma_size : chroma_size);
			ASSERT_GT(graph_buf.virt_addr[j], (uint8_t *)0);
			ASSERT_GT(graph_buf.phys_addr[j], 0ULL);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		printf("%s Get planes %d luma size %lu, chroma size %lu for format %d stride %d vstride %d.\n",
			TAG, planes, luma_size, chroma_size, format, stride, vstride);

		// stride = w+8; vstride = h+16
		stride = w + 8;
		vstride = h + 16;
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		if ((format >= MEM_PIX_FMT_YUV420P) && (format <= MEM_PIX_FMT_YUV400)) {
			ASSERT_EQ(get_ycbcr_info(w, h, format, stride, vstride, &planes,
				&luma_size, &chroma_size, &total_size), 0);
		} else if ((format >= MEM_PIX_FMT_RGB565) && (format <= MEM_PIX_FMT_NV21)){
			ASSERT_EQ(get_rgb_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		} else {
			ASSERT_EQ(get_raw_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		}
		ASSERT_EQ(graph_buf.plane_cnt, planes);
		ASSERT_EQ(graph_buf.format, format);
		ASSERT_EQ(graph_buf.width, w);
		ASSERT_EQ(graph_buf.height, h);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.vstride, vstride);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.flags, flags);
		for (int j = 0; j < graph_buf.plane_cnt; j++) {
			ASSERT_GE(graph_buf.fd[j], 0);
			ASSERT_GT(graph_buf.share_id[j], 0);
			ASSERT_EQ(graph_buf.size[j], (j == 0) ? luma_size : chroma_size);
			ASSERT_GT(graph_buf.virt_addr[j], (uint8_t *)0);
			ASSERT_GT(graph_buf.phys_addr[j], 0ULL);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		printf("%s Get planes %d luma size %lu, chroma size %lu for format %d stride %d vstride %d.\n",
			TAG, planes, luma_size, chroma_size, format, stride, vstride);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}
 */
TEST_F(MemApiTest, test_hb_mem_alloc_graph_com_buf_contiguous_flag) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	int32_t planes, i;
	size_t luma_size = 0, chroma_size = 0, total_size = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test yuv format
	for (format = MEM_PIX_FMT_RGB565; format <= MEM_PIX_FMT_RAW24; format++) {
		printf("%s [%d:%ld] Start Test format %d.\n", TAG, getpid(), gettid(), format);
		flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
		stride = 0;
		vstride = 0;
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		if ((format >= MEM_PIX_FMT_YUV420P) && (format <= MEM_PIX_FMT_YUV400)) {
			ASSERT_EQ(get_ycbcr_info(w, h, format, stride, vstride, &planes,
				&luma_size, &chroma_size, &total_size), 0);
		} else if ((format >= MEM_PIX_FMT_RGB565) && (format <= MEM_PIX_FMT_NV21)){
			ASSERT_EQ(get_rgb_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		} else {
			ASSERT_EQ(get_raw_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		}

		ASSERT_EQ(graph_buf.is_contig, 1);
		for (i = 0; i < planes; i++) {
			if (i == 0) {
				ASSERT_GT(graph_buf.fd[i], 0);
				ASSERT_GT(graph_buf.share_id[0], 0);
			} else {
				ASSERT_LT(graph_buf.fd[i], 0);
				ASSERT_LE(graph_buf.share_id[i], 0);
			}
			ASSERT_EQ(graph_buf.size[i], (i == 0) ? luma_size : chroma_size);
			ASSERT_GT(graph_buf.virt_addr[i], (uint8_t *)0);
			ASSERT_GT(graph_buf.phys_addr[i], 0ULL);
			if (i > 0) {
				ASSERT_EQ(graph_buf.virt_addr[i], graph_buf.virt_addr[0] + luma_size + (i - 1) * chroma_size);
				ASSERT_EQ(graph_buf.phys_addr[i], graph_buf.phys_addr[0] + luma_size + (i - 1) * chroma_size);
			}
		}
		ASSERT_EQ(graph_buf.plane_cnt, planes);
		ASSERT_EQ(graph_buf.format, format);
		ASSERT_EQ(graph_buf.width, w);
		ASSERT_EQ(graph_buf.height, h);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.vstride, vstride);
		ASSERT_EQ(graph_buf.flags, flags);

		compare_get_graphic_buf(&graph_buf, &info, info.plane_cnt);

		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		printf("%s Get planes %d luma size %lu, chroma size %lu for format %d stride %d vstride %d.\n",
			TAG, planes, luma_size, chroma_size, format, stride, vstride);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test yuv format
	for (format = MEM_PIX_FMT_RGB565; format <= MEM_PIX_FMT_RAW24; format++) {
		printf("%s [%d:%ld] Start Test format %d.\n", TAG, getpid(), gettid(), format);
		flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
		stride = 0;
		vstride = 0;
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		if ((format >= MEM_PIX_FMT_YUV420P) && (format <= MEM_PIX_FMT_YUV400)) {
			ASSERT_EQ(get_ycbcr_info(w, h, format, stride, vstride, &planes,
				&luma_size, &chroma_size, &total_size), 0);
		} else if ((format >= MEM_PIX_FMT_RGB565) && (format <= MEM_PIX_FMT_NV21)){
			ASSERT_EQ(get_rgb_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		} else {
			ASSERT_EQ(get_raw_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		}

		ASSERT_EQ(graph_buf.is_contig, 1);
		for (i = 0; i < planes; i++) {
			if (i == 0) {
				ASSERT_GT(graph_buf.fd[i], 0);
				ASSERT_GT(graph_buf.share_id[0], 0);
			} else {
				ASSERT_LT(graph_buf.fd[i], 0);
				ASSERT_LE(graph_buf.share_id[i], 0);
			}
			ASSERT_EQ(graph_buf.size[i], (i == 0) ? luma_size : chroma_size);
			ASSERT_GT(graph_buf.virt_addr[i], (uint8_t *)0);
			ASSERT_GT(graph_buf.phys_addr[i], 0ULL);
			if (i > 0) {
				ASSERT_EQ(graph_buf.virt_addr[i], graph_buf.virt_addr[0] + luma_size + (i - 1) * chroma_size);
				ASSERT_EQ(graph_buf.phys_addr[i], graph_buf.phys_addr[0] + luma_size + (i - 1) * chroma_size);
			}
		}
		ASSERT_EQ(graph_buf.plane_cnt, planes);
		ASSERT_EQ(graph_buf.format, format);
		ASSERT_EQ(graph_buf.width, w);
		ASSERT_EQ(graph_buf.height, h);
		ASSERT_EQ(graph_buf.stride, stride);
		ASSERT_EQ(graph_buf.vstride, vstride);
		ASSERT_EQ(graph_buf.flags, flags);

		compare_get_graphic_buf(&graph_buf, &info, info.plane_cnt);

		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		printf("%s Get planes %d luma size %lu, chroma size %lu for format %d stride %d vstride %d.\n",
			TAG, planes, luma_size, chroma_size, format, stride, vstride);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_get_graphic_buf) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	hb_mem_common_buf_t com_info = {0, };
	int32_t planes;
	size_t luma_size, chroma_size, total_size;
	int32_t fd;

	// test before open
	fd = -1;
	ASSERT_EQ(hb_mem_get_graph_buf(fd, &info), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	ASSERT_EQ(hb_mem_get_graph_buf(fd, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_graph_buf(fd, &info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_graph_buf(fd, &info), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test output informations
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
	for (int j = 0; j < graph_buf.plane_cnt; j++) {
		ASSERT_GE(graph_buf.fd[j], 0);
		ASSERT_GE(graph_buf.share_id[j], 0);
		ASSERT_EQ(graph_buf.size[j], (j == 0) ? luma_size : chroma_size);
		ASSERT_GT(graph_buf.virt_addr[j], (uint8_t *)0);
		ASSERT_GT(graph_buf.phys_addr[j], 0ULL);
	}
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_com_buf(graph_buf.fd[0], &com_info), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test open module again
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	fd = -1;
	ASSERT_EQ(hb_mem_get_graph_buf(fd, &info), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	ASSERT_EQ(hb_mem_get_graph_buf(fd, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_graph_buf(fd, &info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_graph_buf(fd, &info), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test output informations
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
	for (int j = 0; j < graph_buf.plane_cnt; j++) {
		ASSERT_GE(graph_buf.fd[j], 0);
		ASSERT_GE(graph_buf.share_id[j], 0);
		ASSERT_EQ(graph_buf.size[j], (j == 0) ? luma_size : chroma_size);
		ASSERT_GT(graph_buf.virt_addr[j], (uint8_t *)0);
		ASSERT_GT(graph_buf.phys_addr[j], 0ULL);
	}
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_com_buf(graph_buf.fd[0], &com_info), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test open module again
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_free_buf) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 4; // 4k
	int32_t fd;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t com_buf2 = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t graph_buf2 = {0, };

	// test before open
	fd = -1;
	ASSERT_EQ(hb_mem_free_buf(fd), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	ASSERT_EQ(hb_mem_free_buf(fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_free_buf(fd), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test graph buffer
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf2),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf2.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[graph_buf.plane_cnt - 1]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test graph buffer
	for (format = MEM_PIX_FMT_RGB565; format <= MEM_PIX_FMT_YUV400; format++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[graph_buf.plane_cnt - 1]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	// test common buffer
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf2), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf2.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), (int32_t)HB_MEM_ERR_INVALID_FD);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	fd = -1;
	ASSERT_EQ(hb_mem_free_buf(fd), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	ASSERT_EQ(hb_mem_free_buf(fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_free_buf(fd), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test graph buffer
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf2),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf2.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[graph_buf.plane_cnt - 1]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test graph buffer
	for (format = MEM_PIX_FMT_RGB565; format <= MEM_PIX_FMT_YUV400; format++) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[graph_buf.plane_cnt - 1]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	}

	// test common buffer
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf2), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf2.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), (int32_t)HB_MEM_ERR_INVALID_FD);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

//todo: offset != 0, offset + offset_size < size
TEST_F(MemApiTest, test_hb_mem_invalidate_buf) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	int32_t fd;
	uint64_t offset, offset_size;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };

	offset = 0;
	offset_size = size / 2;
	// test before open
	fd = -1;
	ASSERT_EQ(hb_mem_invalidate_buf(fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	offset_size = 0;
	ASSERT_EQ(hb_mem_invalidate_buf(fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	offset_size = size / 2;
	ASSERT_EQ(hb_mem_invalidate_buf(fd, offset, offset_size), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	offset = size;
	ASSERT_EQ(hb_mem_invalidate_buf(fd, offset, offset_size), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_invalidate_buf(fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = graph_buf.size[0];
	offset = 0;
	ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, offset_size), (int32_t)0);
	offset = 1;
	ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	offset_size = graph_buf.size[0] + 1;
	ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	offset = graph_buf.size[0];
	ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset = 0;
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	offset_size = size + 1;
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test uncached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, offset_size), (int32_t)0);
	offset_size = graph_buf.size[0] + 1;
	ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test uncached common buffer
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	offset_size = size + 1;
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test module open again
	ASSERT_EQ(hb_mem_invalidate_buf(fd, offset, offset_size), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_invalidate_buf(fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, offset_size), (int32_t)0);
	offset_size = graph_buf.size[0] + 1;
	ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	offset_size = size + 1;
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test uncached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, offset_size), (int32_t)0);
	offset_size = graph_buf.size[0] + 1;
	ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test uncached common buffer
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	offset_size = size + 1;
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_FD);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_invalidate_buf_time) {
	uint64_t size = 1024 * 1024 * 40; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t offset = 0, offset_size;
	hb_mem_common_buf_t com_buf = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	offset_size = size;
	startTime = get_time_us();
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	// test uncached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	offset_size = size;
	startTime = get_time_us();
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	endTime = get_time_us();
	deltaTime2 = endTime - startTime;
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	ASSERT_GT(deltaTime1, deltaTime2);
	printf("%s Delta time1 %lu time2 %lu.\n", TAG, deltaTime1, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_flush_buf) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	int32_t fd;
	uint64_t offset, offset_size;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };

	offset = 0;
	offset_size = size / 2;
	// test before open
	fd = -1;
	ASSERT_EQ(hb_mem_flush_buf(fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	offset_size = 0;
	ASSERT_EQ(hb_mem_flush_buf(fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	offset_size = size / 2;
	ASSERT_EQ(hb_mem_flush_buf(fd, offset, offset_size), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_flush_buf(fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_flush_buf(graph_buf.fd[0], offset, offset_size), (int32_t)0);
	offset = 1;
	ASSERT_EQ(hb_mem_flush_buf(graph_buf.fd[0], offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	offset = 0;
	offset_size = graph_buf.size[0] + 1;
	ASSERT_EQ(hb_mem_flush_buf(graph_buf.fd[0], offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_flush_buf(graph_buf.fd[0], offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = size;
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	offset_size = size + 1;
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test uncached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_flush_buf(graph_buf.fd[0], offset, offset_size), (int32_t)0);
	offset_size = graph_buf.size[0] + 1;
	ASSERT_EQ(hb_mem_flush_buf(graph_buf.fd[0], offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_flush_buf(graph_buf.fd[0], offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test uncached common buffer
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = size;
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	offset_size = size + 1;
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_FD);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test module open again
	ASSERT_EQ(hb_mem_flush_buf(fd, offset, offset_size), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_flush_buf(fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_flush_buf(graph_buf.fd[0], offset, offset_size), (int32_t)0);
	offset_size = graph_buf.size[0] + 1;
	ASSERT_EQ(hb_mem_flush_buf(graph_buf.fd[0], offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_flush_buf(graph_buf.fd[0], offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = size;
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	offset_size = size + 1;
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test uncached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_flush_buf(graph_buf.fd[0], offset, offset_size), (int32_t)0);
	offset_size = graph_buf.size[0] + 1;
	ASSERT_EQ(hb_mem_flush_buf(graph_buf.fd[0], offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_flush_buf(graph_buf.fd[0], offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test uncached common buffer
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = size;
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	offset_size = size + 1;
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_INVALID_FD);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_flush_buf_time) {
	uint64_t size = 1024 * 1024 * 40; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t offset = 0, offset_size;
	hb_mem_common_buf_t com_buf = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	offset_size = size;
	startTime = get_time_us();
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	// test uncached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	offset_size = size;
	startTime = get_time_us();
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	endTime = get_time_us();
	deltaTime2 = endTime - startTime;
	printf("%s Delta time1 %lu time2 %lu.\n", TAG, deltaTime1, deltaTime2);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	ASSERT_GT(deltaTime1, deltaTime2);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_is_valid_buf) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	uint64_t virt_addr, test_size, total_size;
	int32_t valid, i;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };

	// test before open
	virt_addr = 1ULL;
	test_size = 0;
	ASSERT_EQ(hb_mem_is_valid_buf(virt_addr, test_size, &valid), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	test_size = 1;
	virt_addr = 0ULL;
	ASSERT_EQ(hb_mem_is_valid_buf(virt_addr, test_size, &valid), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1ULL;
	ASSERT_EQ(hb_mem_is_valid_buf(virt_addr, test_size, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_is_valid_buf(virt_addr, test_size, &valid), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_is_valid_buf(virt_addr, test_size, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test uncontiguous graph informations
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i], 1, &valid), (int32_t)0);
		ASSERT_EQ(valid, (int32_t)1);
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i], graph_buf.size[i], &valid), (int32_t)0);
		ASSERT_EQ(valid, (int32_t)1);
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i], graph_buf.size[i] + 1, &valid), (int32_t)0);
		ASSERT_EQ(valid, (int32_t)0);
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i] - 1, 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
		ASSERT_EQ(valid, (int32_t)0);
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i] + graph_buf.size[i], 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
		ASSERT_EQ(valid, (int32_t)0);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[0], 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(valid, (int32_t)0);

	// test contiguous graph informations
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	total_size = graph_buf.size[0] + graph_buf.size[1] + graph_buf.size[2];
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i], 1, &valid), (int32_t)0);
		ASSERT_EQ(valid, (int32_t)1);
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i], graph_buf.size[i], &valid), (int32_t)0);
		ASSERT_EQ(valid, (int32_t)1);
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i], total_size + 1, &valid), (int32_t)0);
		ASSERT_EQ(valid, (int32_t)0);
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i] + total_size, 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[0], 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(valid, (int32_t)0);

	// test common informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, 1, &valid), (int32_t)0);
	ASSERT_EQ(valid, (int32_t)1);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, com_buf.size, &valid), (int32_t)0);
	ASSERT_EQ(valid, (int32_t)1);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, com_buf.size + 1, &valid), (int32_t)0);
	ASSERT_EQ(valid, (int32_t)0);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr - 1, 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(valid, (int32_t)0);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr + com_buf.size, 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(valid, (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(valid, (int32_t)0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[0], 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(valid, (int32_t)0);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, 1, &valid), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	virt_addr = 1ULL;
	test_size = 0;
	ASSERT_EQ(hb_mem_is_valid_buf(virt_addr, test_size, &valid), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	test_size = 1;
	virt_addr = 0ULL;
	ASSERT_EQ(hb_mem_is_valid_buf(virt_addr, test_size, &valid), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1ULL;
	ASSERT_EQ(hb_mem_is_valid_buf(virt_addr, test_size, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_is_valid_buf(virt_addr, test_size, &valid), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_is_valid_buf(virt_addr, test_size, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test uncontiguous graph informations
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i], 1, &valid), (int32_t)0);
		ASSERT_EQ(valid, (int32_t)1);
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i], graph_buf.size[i], &valid), (int32_t)0);
		ASSERT_EQ(valid, (int32_t)1);
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i], graph_buf.size[i] + 1, &valid), (int32_t)0);
		ASSERT_EQ(valid, (int32_t)0);
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i] - 1, 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
		ASSERT_EQ(valid, (int32_t)0);
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i] + graph_buf.size[i], 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
		ASSERT_EQ(valid, (int32_t)0);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[0], 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(valid, (int32_t)0);

	// test contiguous graph informations
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	total_size = graph_buf.size[0] + graph_buf.size[1] + graph_buf.size[2];
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i], 1, &valid), (int32_t)0);
		ASSERT_EQ(valid, (int32_t)1);
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i], graph_buf.size[i], &valid), (int32_t)0);
		ASSERT_EQ(valid, (int32_t)1);
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i], total_size + 1, &valid), (int32_t)0);
		ASSERT_EQ(valid, (int32_t)0);
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i] + total_size, 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[0], 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(valid, (int32_t)0);

	// test common informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, 1, &valid), (int32_t)0);
	ASSERT_EQ(valid, (int32_t)1);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, com_buf.size, &valid), (int32_t)0);
	ASSERT_EQ(valid, (int32_t)1);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, com_buf.size + 1, &valid), (int32_t)0);
	ASSERT_EQ(valid, (int32_t)0);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr - 1, 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(valid, (int32_t)0);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr + com_buf.size, 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(valid, (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(valid, (int32_t)0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[0], 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(valid, (int32_t)0);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, 1, &valid), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_get_phys_addr) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4, total_size; // 4k
	uint64_t virt_addr, phys_addr;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t i;

	// test before open
	virt_addr = 0;
	ASSERT_EQ(hb_mem_get_phys_addr(virt_addr, &phys_addr), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	ASSERT_EQ(hb_mem_get_phys_addr(virt_addr, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_phys_addr(virt_addr, &phys_addr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_phys_addr(virt_addr, &phys_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test uncontiguous graph informations
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i ++) {
		ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i], &phys_addr), (int32_t)0);
		ASSERT_EQ(phys_addr, graph_buf.phys_addr[i]);
		ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i] + graph_buf.size[i] - 1, &phys_addr), (int32_t)0);
		ASSERT_EQ(phys_addr, graph_buf.phys_addr[i] + graph_buf.size[i] - 1);
		ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i] - 1, &phys_addr),
					(int32_t)HB_MEM_ERR_INVALID_VADDR);
		ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i] + graph_buf.size[i], &phys_addr),
					(int32_t)HB_MEM_ERR_INVALID_VADDR);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[0], &phys_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test contiguous graph informations
	flags |= HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	total_size = graph_buf.size[0] + graph_buf.size[1] + graph_buf.size[2];
	for (i = 0; i < graph_buf.plane_cnt; i ++) {
		ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i], &phys_addr), (int32_t)0);
		ASSERT_EQ(phys_addr, graph_buf.phys_addr[i]);
		ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i] + graph_buf.size[i] - 1, &phys_addr), (int32_t)0);
		ASSERT_EQ(phys_addr, graph_buf.phys_addr[i] + graph_buf.size[i] - 1);
		//ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i] - 1, &phys_addr),
		//			(int32_t)HB_MEM_ERR_INVALID_VADDR);
		ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i] + total_size, &phys_addr),
					(int32_t)HB_MEM_ERR_INVALID_VADDR);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[0], &phys_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test common informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr, &phys_addr), (int32_t)0);
	ASSERT_EQ(phys_addr, com_buf.phys_addr);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr + com_buf.size - 1, &phys_addr), (int32_t)0);
	ASSERT_EQ(phys_addr, com_buf.phys_addr + com_buf.size - 1);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr - 1, &phys_addr),
				(int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr + com_buf.size, &phys_addr),
				(int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr, &phys_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[0], &phys_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr, &phys_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr, &phys_addr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	virt_addr = 0;
	ASSERT_EQ(hb_mem_get_phys_addr(virt_addr, &phys_addr), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	ASSERT_EQ(hb_mem_get_phys_addr(virt_addr, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_phys_addr(virt_addr, &phys_addr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_phys_addr(virt_addr, &phys_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test uncontiguous graph informations
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i ++) {
		ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i], &phys_addr), (int32_t)0);
		ASSERT_EQ(phys_addr, graph_buf.phys_addr[i]);
		ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i] + graph_buf.size[i] - 1, &phys_addr), (int32_t)0);
		ASSERT_EQ(phys_addr, graph_buf.phys_addr[i] + graph_buf.size[i] - 1);
		ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i] - 1, &phys_addr),
					(int32_t)HB_MEM_ERR_INVALID_VADDR);
		ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i] + graph_buf.size[i], &phys_addr),
					(int32_t)HB_MEM_ERR_INVALID_VADDR);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[0], &phys_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test contiguous graph informations
	flags |= HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	total_size = graph_buf.size[0] + graph_buf.size[1] + graph_buf.size[2];
	for (i = 0; i < graph_buf.plane_cnt; i ++) {
		ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i], &phys_addr), (int32_t)0);
		ASSERT_EQ(phys_addr, graph_buf.phys_addr[i]);
		ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i] + graph_buf.size[i] - 1, &phys_addr), (int32_t)0);
		ASSERT_EQ(phys_addr, graph_buf.phys_addr[i] + graph_buf.size[i] - 1);
		//ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i] - 1, &phys_addr),
		//			(int32_t)HB_MEM_ERR_INVALID_VADDR);
		ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i] + total_size, &phys_addr),
					(int32_t)HB_MEM_ERR_INVALID_VADDR);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[0], &phys_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test common informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr, &phys_addr), (int32_t)0);
	ASSERT_EQ(phys_addr, com_buf.phys_addr);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr + com_buf.size - 1, &phys_addr), (int32_t)0);
	ASSERT_EQ(phys_addr, com_buf.phys_addr + com_buf.size - 1);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr - 1, &phys_addr),
				(int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr + com_buf.size, &phys_addr),
				(int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr, &phys_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[0], &phys_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr, &phys_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr, &phys_addr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

//todo: double operation
TEST_F(MemApiTest, test_hb_mem_invalidate_buf_with_vaddr) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	uint64_t offset_size;
	uint64_t virt_addr;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };

	offset_size = 0;
	// test before open
	virt_addr = 0;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr(virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr(virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	offset_size = 1;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr(virt_addr, offset_size), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr(virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)0);
	offset_size = graph_buf.size[0] + 1;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)0);
	offset_size = size + 1;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test uncached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)0);
	offset_size = graph_buf.size[0] + 1;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test uncached common buffer
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)0);
	offset_size = size + 1;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test module open again
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr(virt_addr, offset_size), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr(virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)0);
	offset_size = graph_buf.size[0] + 1;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)0);
	offset_size = size + 1;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test uncached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)0);
	offset_size = graph_buf.size[0] + 1;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test uncached common buffer
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)0);
	offset_size = size + 1;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr(virt_addr, offset_size), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_flush_buf_with_vaddr) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	uint64_t offset_size;
	uint64_t virt_addr;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };

	offset_size = 0;
	// test before open
	virt_addr = 0;
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr(virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr(virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	offset_size = 1;
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr(virt_addr, offset_size), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr(virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)0);
	offset_size = graph_buf.size[0] + 1;
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = size;
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)0);
	offset_size = size + 1;
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test uncached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)0);
	offset_size = graph_buf.size[0] + 1;
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test uncached common buffer
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = size;
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)0);
	offset_size = size + 1;
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test module open again
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr(virt_addr, offset_size), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr(virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)0);
	offset_size = graph_buf.size[0] + 1;
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = size;
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)0);
	offset_size = size + 1;
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test uncached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)0);
	offset_size = graph_buf.size[0] + 1;
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test uncached common buffer
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset_size = size;
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)0);
	offset_size = size + 1;
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr(virt_addr, offset_size), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_get_buf_info) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	uint64_t virt_addr, test_size;
	uint64_t start_virt;
	uint64_t total_size;
	int64_t out_flags;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t i;

	// test before open
	test_size = 0;
	virt_addr = 0;
	ASSERT_EQ(hb_mem_get_buf_info(virt_addr, &start_virt, &total_size, &out_flags), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	ASSERT_EQ(hb_mem_get_buf_info(virt_addr, NULL, &total_size, &out_flags), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_info(virt_addr, &start_virt, NULL, &out_flags), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_info(virt_addr, &start_virt, &total_size, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_info(virt_addr, &start_virt, &total_size, &out_flags), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_buf_info(virt_addr, &start_virt, &total_size, &out_flags), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test uncontiguous graph informations
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i], &start_virt, &total_size, &out_flags), (int32_t)0);
		ASSERT_EQ(start_virt, (uint64_t)graph_buf.virt_addr[i]);
		ASSERT_EQ(total_size, graph_buf.size[i]);
		ASSERT_EQ(out_flags, graph_buf.flags);
		test_size = graph_buf.size[i] -1;
		ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i] + test_size, &start_virt, &total_size, &out_flags), (int32_t)0);
		ASSERT_EQ(start_virt, (uint64_t)graph_buf.virt_addr[i]);
		ASSERT_EQ(total_size, graph_buf.size[i]);
		ASSERT_EQ(out_flags, graph_buf.flags);
		ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i] - 1, &start_virt, &total_size, &out_flags),
					(int32_t)HB_MEM_ERR_INVALID_VADDR);
		test_size = graph_buf.size[i];
		ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i] + test_size, &start_virt, &total_size, &out_flags),
					(int32_t)HB_MEM_ERR_INVALID_VADDR);
	}

	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[0], &start_virt, &total_size, &out_flags),
				(int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test contiguous graph informations
	flags |= HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i], &start_virt, &total_size, &out_flags), (int32_t)0);
		//ASSERT_EQ(start_virt, graph_buf.virt_addr[i]);
		ASSERT_NE(total_size, graph_buf.size[i]);
		ASSERT_EQ(out_flags, graph_buf.flags);
		test_size = graph_buf.size[i] -1;
		ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i] + test_size, &start_virt, &total_size, &out_flags), (int32_t)0);
		//ASSERT_EQ(start_virt, graph_buf.virt_addr[i]);
		ASSERT_NE(total_size, graph_buf.size[i]);
		ASSERT_EQ(out_flags, graph_buf.flags);
		//ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i] - 1, &start_virt, &total_size, &out_flags),
		//			(int32_t)HB_MEM_ERR_INVALID_VADDR);
		test_size = graph_buf.size[0] + graph_buf.size[1] + graph_buf.size[2];
		ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i] + test_size, &start_virt, &total_size, &out_flags),
					(int32_t)HB_MEM_ERR_INVALID_VADDR);
	}

	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[0], &start_virt, &total_size, &out_flags),
				(int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test common informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start_virt, &total_size, &out_flags), (int32_t)0);
	ASSERT_EQ(start_virt, (uint64_t)com_buf.virt_addr);
	ASSERT_EQ(total_size, com_buf.size);
	ASSERT_EQ(out_flags, com_buf.flags);
	test_size = com_buf.size -1;
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr + test_size, &start_virt, &total_size, &out_flags), (int32_t)0);
	ASSERT_EQ(start_virt, (uint64_t)com_buf.virt_addr);
	ASSERT_EQ(total_size, (uint64_t)com_buf.size);
	ASSERT_EQ(out_flags, com_buf.flags);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr - 1, &start_virt, &total_size, &out_flags),
				(int32_t)HB_MEM_ERR_INVALID_VADDR);
	test_size = com_buf.size;
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr + test_size, &start_virt, &total_size, &out_flags),
				(int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start_virt, &total_size, &out_flags),
				(int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[0], &start_virt, &total_size, &out_flags),
				(int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start_virt, &total_size, &out_flags),
				(int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start_virt, &total_size, &out_flags),
				(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	test_size = 0;
	virt_addr = 0;
	ASSERT_EQ(hb_mem_get_buf_info(virt_addr, &start_virt, &total_size, &out_flags), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	ASSERT_EQ(hb_mem_get_buf_info(virt_addr, NULL, &total_size, &out_flags), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_info(virt_addr, &start_virt, NULL, &out_flags), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_info(virt_addr, &start_virt, &total_size, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_info(virt_addr, &start_virt, &total_size, &out_flags), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_buf_info(virt_addr, &start_virt, &total_size, &out_flags), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test uncontiguous graph informations
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i], &start_virt, &total_size, &out_flags), (int32_t)0);
		ASSERT_EQ(start_virt, (uint64_t)graph_buf.virt_addr[i]);
		ASSERT_EQ(total_size, graph_buf.size[i]);
		ASSERT_EQ(out_flags, graph_buf.flags);
		test_size = graph_buf.size[i] -1;
		ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i] + test_size, &start_virt, &total_size, &out_flags), (int32_t)0);
		ASSERT_EQ(start_virt, (uint64_t)graph_buf.virt_addr[i]);
		ASSERT_EQ(total_size, graph_buf.size[i]);
		ASSERT_EQ(out_flags, graph_buf.flags);
		ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i] - 1, &start_virt, &total_size, &out_flags),
					(int32_t)HB_MEM_ERR_INVALID_VADDR);
		test_size = graph_buf.size[i];
		ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i] + test_size, &start_virt, &total_size, &out_flags),
					(int32_t)HB_MEM_ERR_INVALID_VADDR);
	}

	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[0], &start_virt, &total_size, &out_flags),
				(int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test contiguous graph informations
	flags |= HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i], &start_virt, &total_size, &out_flags), (int32_t)0);
		//ASSERT_EQ(start_virt, graph_buf.virt_addr[i]);
		ASSERT_NE(total_size, graph_buf.size[i]);
		ASSERT_EQ(out_flags, graph_buf.flags);
		test_size = graph_buf.size[i] -1;
		ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i] + test_size, &start_virt, &total_size, &out_flags), (int32_t)0);
		//ASSERT_EQ(start_virt, graph_buf.virt_addr[i]);
		ASSERT_NE(total_size, graph_buf.size[i]);
		ASSERT_EQ(out_flags, graph_buf.flags);
		//ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i] - 1, &start_virt, &total_size, &out_flags),
		//			(int32_t)HB_MEM_ERR_INVALID_VADDR);
		test_size = graph_buf.size[0] + graph_buf.size[1] + graph_buf.size[2];
		ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i] + test_size, &start_virt, &total_size, &out_flags),
					(int32_t)HB_MEM_ERR_INVALID_VADDR);
	}

	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[0], &start_virt, &total_size, &out_flags),
				(int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test common informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start_virt, &total_size, &out_flags), (int32_t)0);
	ASSERT_EQ(start_virt, (uint64_t)com_buf.virt_addr);
	ASSERT_EQ(total_size, com_buf.size);
	ASSERT_EQ(out_flags, com_buf.flags);
	test_size = com_buf.size -1;
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr + test_size, &start_virt, &total_size, &out_flags), (int32_t)0);
	ASSERT_EQ(start_virt, (uint64_t)com_buf.virt_addr);
	ASSERT_EQ(total_size, (uint64_t)com_buf.size);
	ASSERT_EQ(out_flags, com_buf.flags);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr - 1, &start_virt, &total_size, &out_flags),
				(int32_t)HB_MEM_ERR_INVALID_VADDR);
	test_size = com_buf.size;
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr + test_size, &start_virt, &total_size, &out_flags),
				(int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start_virt, &total_size, &out_flags),
				(int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[0], &start_virt, &total_size, &out_flags),
				(int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start_virt, &total_size, &out_flags),
				(int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start_virt, &total_size, &out_flags),
				(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_get_com_buf_with_vaddr) {
	uint64_t size = 1024 * 4; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t virt_addr, tmp_vaddr;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };
	hb_mem_graphic_buf_t graph_info = {0, };

	// test before open
	virt_addr = 0;
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr(virt_addr, &info), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr(virt_addr, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr(virt_addr, &info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr(virt_addr, &info), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test output informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)com_buf.virt_addr, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(info.offset, 0ULL);
	ASSERT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)com_buf.virt_addr, &graph_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	// test output informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	tmp_vaddr = (uint64_t)com_buf.virt_addr + size/2;
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)tmp_vaddr, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(info.offset, tmp_vaddr - (uint64_t)com_buf.virt_addr);
	ASSERT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)com_buf.virt_addr, &graph_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test open module again
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)com_buf.virt_addr, &info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)com_buf.virt_addr, &info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	virt_addr = 0;
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr(virt_addr, &info), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr(virt_addr, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr(virt_addr, &info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr(virt_addr, &info), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test output informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)com_buf.virt_addr, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(info.offset, 0ULL);
	ASSERT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)com_buf.virt_addr, &graph_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	// test output informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	tmp_vaddr = (uint64_t)com_buf.virt_addr + size/2;
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)tmp_vaddr, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(info.offset, tmp_vaddr - (uint64_t)com_buf.virt_addr);
	ASSERT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)com_buf.virt_addr, &graph_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test open module again
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)com_buf.virt_addr, &info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)com_buf.virt_addr, &info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_get_graph_buf_with_vaddr) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	hb_mem_common_buf_t com_info = {0, };
	int32_t planes, i;
	size_t luma_size, chroma_size, total_size;
	uint64_t virt_addr, tmp_vaddr;

	// test before open
	virt_addr = 0;
	ASSERT_EQ(hb_mem_get_graph_buf_with_vaddr(virt_addr, &info), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	ASSERT_EQ(hb_mem_get_graph_buf_with_vaddr(virt_addr, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_graph_buf_with_vaddr(virt_addr, &info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_graph_buf_with_vaddr(virt_addr, &info), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test output informations
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i], &info), 0);
		ASSERT_EQ(get_ycbcr_info(w, h, format, stride, vstride, &planes,
			&luma_size, &chroma_size, &total_size), 0);
		compare_get_graphic_buf(&graph_buf, &info, info.plane_cnt);
		ASSERT_EQ(info.offset[i], 0ULL);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i], &com_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

	// test output informations
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		tmp_vaddr = (uint64_t)graph_buf.virt_addr[i] + graph_buf.size[i]/2;
		ASSERT_EQ(hb_mem_get_graph_buf_with_vaddr(tmp_vaddr, &info), 0);
		ASSERT_EQ(get_ycbcr_info(w, h, format, stride, vstride, &planes,
			&luma_size, &chroma_size, &total_size), 0);
		compare_get_graphic_buf(&graph_buf, &info, info.plane_cnt);
		ASSERT_EQ(info.offset[i], tmp_vaddr - (uint64_t)graph_buf.virt_addr[i]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i], &com_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test open module again
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], &info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], &info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_get_share_info) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	int32_t fd, i;
	int32_t share_client_cnt;
	hb_mem_common_buf_t com_buf = { 0, };
	hb_mem_graphic_buf_t graph_buf = { 0, };
	hb_mem_common_buf_t out_buf[50];

	share_client_cnt = 0;
	// test before open
	fd = -1;
	ASSERT_EQ(hb_mem_get_share_info(fd, &share_client_cnt), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	ASSERT_EQ(hb_mem_get_share_info(fd, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_share_info(fd, &share_client_cnt), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_share_info(fd, &share_client_cnt), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_share_info(graph_buf.fd[i], &share_client_cnt), (int32_t)0);
		ASSERT_EQ(share_client_cnt, 1);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_share_info(graph_buf.fd[0], &share_client_cnt), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_share_info(com_buf.fd, &share_client_cnt), (int32_t)0);
	ASSERT_EQ(share_client_cnt, 1);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_share_info(com_buf.fd, &share_client_cnt), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_share_info(com_buf.fd, &share_client_cnt), (int32_t)0);
	ASSERT_EQ(share_client_cnt, 1);
	for (i = 0; i < 50; i++) {
		ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf[i]), (int32_t)0);
		ASSERT_EQ(hb_mem_get_share_info(com_buf.fd, &share_client_cnt), (int32_t)0);
		ASSERT_EQ(share_client_cnt, i + 1 + 1);
		ASSERT_EQ(hb_mem_get_share_info(out_buf[i].fd, &share_client_cnt), (int32_t)0);
		ASSERT_EQ(share_client_cnt, i + 1 + 1);
	}
	for (i = 0; i < 50; i++) {
		ASSERT_EQ(hb_mem_free_buf(out_buf[i].fd), 0);
	}
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_share_info(com_buf.fd, &share_client_cnt), (int32_t)HB_MEM_ERR_INVALID_FD);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test module open again
	ASSERT_EQ(hb_mem_get_share_info(com_buf.fd, &share_client_cnt), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_share_info(com_buf.fd, &share_client_cnt), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_share_info(graph_buf.fd[i], &share_client_cnt), (int32_t)0);
		ASSERT_EQ(share_client_cnt, 1);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_share_info(graph_buf.fd[0], &share_client_cnt), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_share_info(com_buf.fd, &share_client_cnt), (int32_t)0);
	ASSERT_EQ(share_client_cnt, 1);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_share_info(com_buf.fd, &share_client_cnt), (int32_t)HB_MEM_ERR_INVALID_FD);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_share_info(com_buf.fd, &share_client_cnt), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

//todo: 修改virt_addr的偏移量
TEST_F(MemApiTest, test_hb_mem_get_share_info_with_vaddr) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	int32_t i;
	uint64_t virt_addr;
	int32_t share_client_cnt;
	hb_mem_common_buf_t com_buf = { 0, };
	hb_mem_graphic_buf_t graph_buf = { 0, };
	hb_mem_common_buf_t out_buf[50];

	share_client_cnt = 0;
	// test before open
	virt_addr = 0;
	ASSERT_EQ(hb_mem_get_share_info_with_vaddr(virt_addr, &share_client_cnt), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	ASSERT_EQ(hb_mem_get_share_info_with_vaddr(virt_addr, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_share_info_with_vaddr(virt_addr, &share_client_cnt), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_share_info_with_vaddr(virt_addr, &share_client_cnt), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)graph_buf.virt_addr[i], &share_client_cnt), (int32_t)0);
		ASSERT_EQ(share_client_cnt, 1);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)graph_buf.virt_addr[0], &share_client_cnt), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_client_cnt), (int32_t)0);
	ASSERT_EQ(share_client_cnt, 1);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_client_cnt), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_client_cnt), (int32_t)0);
	ASSERT_EQ(share_client_cnt, 1);
	for (i = 0; i < 50; i++) {
		ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf[i]), (int32_t)0);
		ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_client_cnt), (int32_t)0);
		ASSERT_EQ(share_client_cnt, i + 1 + 1);
		ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)out_buf[i].virt_addr, &share_client_cnt), (int32_t)0);
		ASSERT_EQ(share_client_cnt, i + 1 + 1);
	}
	for (i = 0; i < 50; i++) {
		ASSERT_EQ(hb_mem_free_buf(out_buf[i].fd), 0);
	}
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_client_cnt), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test module open again
	ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_client_cnt), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_client_cnt), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)graph_buf.virt_addr[i], &share_client_cnt), (int32_t)0);
		ASSERT_EQ(share_client_cnt, 1);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)graph_buf.virt_addr[0], &share_client_cnt), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_client_cnt), (int32_t)0);
	ASSERT_EQ(share_client_cnt, 1);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_client_cnt), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_client_cnt), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_wait_share_status) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	int32_t fd, i;
	int32_t share_client_cnt = 0;
	int64_t timeout = 0;
	hb_mem_common_buf_t com_buf = { 0, };
	hb_mem_graphic_buf_t graph_buf = { 0, };
	//hb_mem_common_buf_t out_buf[50];

	share_client_cnt = 0;
	// test before open
	fd = -1;
	ASSERT_EQ(hb_mem_wait_share_status(fd, share_client_cnt, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	share_client_cnt = -1;
	ASSERT_EQ(hb_mem_wait_share_status(fd, share_client_cnt, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	share_client_cnt = 0;
	ASSERT_EQ(hb_mem_wait_share_status(fd, share_client_cnt, timeout), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_wait_share_status(fd, share_client_cnt, timeout), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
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
		share_client_cnt = 0;
		timeout = 10;
		ASSERT_EQ(hb_mem_wait_share_status(graph_buf.fd[i], share_client_cnt, timeout),
			(int32_t)HB_MEM_ERR_TIMEOUT);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_share_status(fd, share_client_cnt, timeout), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	timeout = 0;
	share_client_cnt = 0;
	ASSERT_EQ(hb_mem_wait_share_status(com_buf.fd, share_client_cnt, timeout),
		(int32_t)HB_MEM_ERR_WAIT_SHARE_FAILURE);
	share_client_cnt = 1;
	ASSERT_EQ(hb_mem_wait_share_status(com_buf.fd, share_client_cnt, timeout),
		(int32_t)0);
	share_client_cnt = 2;
	ASSERT_EQ(hb_mem_wait_share_status(com_buf.fd, share_client_cnt, timeout),
		(int32_t)0);
	share_client_cnt = 0;
	timeout = 10;
	ASSERT_EQ(hb_mem_wait_share_status(com_buf.fd, share_client_cnt, timeout),
		(int32_t)HB_MEM_ERR_TIMEOUT);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_share_status(com_buf.fd, share_client_cnt, timeout),
		(int32_t)HB_MEM_ERR_INVALID_FD);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test module open again
	ASSERT_EQ(hb_mem_wait_share_status(com_buf.fd, share_client_cnt, timeout), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_wait_share_status(com_buf.fd, share_client_cnt, timeout), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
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
		share_client_cnt = 0;
		timeout = 10;
		ASSERT_EQ(hb_mem_wait_share_status(graph_buf.fd[i], share_client_cnt, timeout),
			(int32_t)HB_MEM_ERR_TIMEOUT);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_share_status(com_buf.fd, share_client_cnt, timeout),
		(int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	timeout = 0;
	share_client_cnt = 0;
	ASSERT_EQ(hb_mem_wait_share_status(com_buf.fd, share_client_cnt, timeout),
		(int32_t)HB_MEM_ERR_WAIT_SHARE_FAILURE);
	share_client_cnt = 1;
	ASSERT_EQ(hb_mem_wait_share_status(com_buf.fd, share_client_cnt, timeout),
		(int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_share_status(com_buf.fd, share_client_cnt, timeout),
		(int32_t)HB_MEM_ERR_INVALID_FD);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_wait_share_status(com_buf.fd, share_client_cnt, timeout),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_wait_share_status_with_vaddr) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	int32_t i;
	uint64_t virt_addr;
	int32_t share_client_cnt = 0;
	int64_t timeout = 0;
	hb_mem_common_buf_t com_buf = { 0, };
	hb_mem_graphic_buf_t graph_buf = { 0, };
	//hb_mem_common_buf_t out_buf[50];

	share_client_cnt = 0;
	// test before open
	virt_addr = 0;
	ASSERT_EQ(hb_mem_wait_share_status_with_vaddr(virt_addr, share_client_cnt, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	share_client_cnt = -1;
	ASSERT_EQ(hb_mem_wait_share_status_with_vaddr(virt_addr, share_client_cnt, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	share_client_cnt = 0;
	ASSERT_EQ(hb_mem_wait_share_status_with_vaddr(virt_addr, share_client_cnt, timeout), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_wait_share_status_with_vaddr(virt_addr, share_client_cnt, timeout), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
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
		share_client_cnt = 0;
		timeout = 10;
		ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)graph_buf.virt_addr[i], share_client_cnt, timeout),
			(int32_t)HB_MEM_ERR_TIMEOUT);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_share_status_with_vaddr(virt_addr, share_client_cnt, timeout), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	timeout = 0;
	share_client_cnt = 0;
	ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)com_buf.virt_addr, share_client_cnt, timeout),
		(int32_t)HB_MEM_ERR_WAIT_SHARE_FAILURE);
	share_client_cnt = 1;
	ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)com_buf.virt_addr, share_client_cnt, timeout),
		(int32_t)0);
	share_client_cnt = 2;
	ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)com_buf.virt_addr, share_client_cnt, timeout),
		(int32_t)0);
	share_client_cnt = 0;
	timeout = 10;
	ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)com_buf.virt_addr, share_client_cnt, timeout),
		(int32_t)HB_MEM_ERR_TIMEOUT);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)com_buf.virt_addr, share_client_cnt, timeout),
		(int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test module open again
	ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)com_buf.virt_addr, share_client_cnt, timeout), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)com_buf.virt_addr, share_client_cnt, timeout), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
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
		share_client_cnt = 0;
		timeout = 10;
		ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)graph_buf.virt_addr[i], share_client_cnt, timeout),
			(int32_t)HB_MEM_ERR_TIMEOUT);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)com_buf.virt_addr, share_client_cnt, timeout),
		(int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	timeout = 0;
	share_client_cnt = 0;
	ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)com_buf.virt_addr, share_client_cnt, timeout),
		(int32_t)HB_MEM_ERR_WAIT_SHARE_FAILURE);
	share_client_cnt = 1;
	ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)com_buf.virt_addr, share_client_cnt, timeout),
		(int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)com_buf.virt_addr, share_client_cnt, timeout),
		(int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)com_buf.virt_addr, share_client_cnt, timeout),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_free_buf_with_vaddr) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	uint64_t virt_addr;

	virt_addr = 0;
	ASSERT_EQ(hb_mem_free_buf_with_vaddr(virt_addr), HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	ASSERT_EQ(hb_mem_free_buf_with_vaddr(virt_addr), HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0]), 0);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0] + 1), HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_module_close(), 0);

	//test reopen
	virt_addr = 0;
	ASSERT_EQ(hb_mem_free_buf_with_vaddr(virt_addr), HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	ASSERT_EQ(hb_mem_free_buf_with_vaddr(virt_addr), HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0]), 0);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0] + 1), HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_module_close(), 0);
}

#define MAX_PROCESS_INFO 16
TEST_F(MemApiTest, test_hb_mem_get_buffer_process_info) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	uint64_t size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t graph_outbuf = {0, };
	int32_t pid[MAX_PROCESS_INFO + 1];
	int32_t ret_num, i;

	// test before open
	ASSERT_EQ(hb_mem_get_buffer_process_info(0, pid, MAX_PROCESS_INFO, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info(0x1, NULL, MAX_PROCESS_INFO, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info(0x1, pid, MAX_PROCESS_INFO + 1, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info(0x1, pid, 0, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info(0x1, pid, -1, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info(0x1, pid, MAX_PROCESS_INFO, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info(0x1, pid, 1, &ret_num), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_buffer_process_info(0, pid, MAX_PROCESS_INFO, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info(0x1, NULL, MAX_PROCESS_INFO, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info(0x1, pid, MAX_PROCESS_INFO + 1, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info(0x1, pid, 0, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info(0x1, pid, -1, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info(0x1, pid, MAX_PROCESS_INFO, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info(0x1, pid, 1, &ret_num), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test common buffer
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

	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)in_buf.virt_addr, pid, 1, &ret_num), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(ret_num, 1);
	ASSERT_EQ(pid[0], getpid());
	ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)in_buf.virt_addr, pid, MAX_PROCESS_INFO, &ret_num), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(ret_num, 1);
	ASSERT_EQ(pid[0], getpid());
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
	ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)out_buf.virt_addr, pid, 1, &ret_num), HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)out_buf.virt_addr, pid, MAX_PROCESS_INFO, &ret_num), HB_MEM_ERR_INVALID_VADDR);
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
	ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)in_buf.virt_addr, pid, 1, &ret_num), HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)in_buf.virt_addr, pid, MAX_PROCESS_INFO, &ret_num), HB_MEM_ERR_INVALID_VADDR);

	//test graph buffer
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
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)graph_outbuf.virt_addr[i], pid, 1, &ret_num), HB_MEM_ERR_INVALID_VADDR);
		ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)graph_outbuf.virt_addr[i], pid, MAX_PROCESS_INFO, &ret_num), HB_MEM_ERR_INVALID_VADDR);
	}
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
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)graph_buf.virt_addr[i], pid, 1, &ret_num), HB_MEM_ERR_INVALID_VADDR);
		ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)graph_buf.virt_addr[i], pid, MAX_PROCESS_INFO, &ret_num), HB_MEM_ERR_INVALID_VADDR);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)in_buf.virt_addr, pid, 1, &ret_num), HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)in_buf.virt_addr, pid, MAX_PROCESS_INFO, &ret_num), HB_MEM_ERR_MODULE_NOT_FOUND);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)graph_buf.virt_addr[i], pid, 1, &ret_num), HB_MEM_ERR_MODULE_NOT_FOUND);
		ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)graph_buf.virt_addr[i], pid, MAX_PROCESS_INFO, &ret_num), HB_MEM_ERR_MODULE_NOT_FOUND);
	}

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_buffer_process_info(0, pid, MAX_PROCESS_INFO, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info(0x1, NULL, MAX_PROCESS_INFO, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info(0x1, pid, MAX_PROCESS_INFO + 1, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info(0x1, pid, 0, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info(0x1, pid, -1, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info(0x1, pid, MAX_PROCESS_INFO, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info(0x1, pid, 1, &ret_num), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test common buffer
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

	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)in_buf.virt_addr, pid, 1, &ret_num), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(ret_num, 1);
	ASSERT_EQ(pid[0], getpid());
	ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)in_buf.virt_addr, pid, MAX_PROCESS_INFO, &ret_num), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(ret_num, 1);
	ASSERT_EQ(pid[0], getpid());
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
	ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)out_buf.virt_addr, pid, 1, &ret_num), HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)out_buf.virt_addr, pid, MAX_PROCESS_INFO, &ret_num), HB_MEM_ERR_INVALID_VADDR);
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
	ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)in_buf.virt_addr, pid, 1, &ret_num), HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)in_buf.virt_addr, pid, MAX_PROCESS_INFO, &ret_num), HB_MEM_ERR_INVALID_VADDR);

	//test graph buffer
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
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)graph_outbuf.virt_addr[i], pid, 1, &ret_num), HB_MEM_ERR_INVALID_VADDR);
		ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)graph_outbuf.virt_addr[i], pid, MAX_PROCESS_INFO, &ret_num), HB_MEM_ERR_INVALID_VADDR);
	}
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
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)graph_buf.virt_addr[i], pid, 1, &ret_num), HB_MEM_ERR_INVALID_VADDR);
		ASSERT_EQ(hb_mem_get_buffer_process_info((uint64_t)graph_buf.virt_addr[i], pid, MAX_PROCESS_INFO, &ret_num), HB_MEM_ERR_INVALID_VADDR);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_get_buffer_process_info_with_share_id) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	uint64_t size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t graph_outbuf = {0, };
	int32_t pid[MAX_PROCESS_INFO + 1];
	int32_t ret_num, i;

	// test before open
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id(-1, pid, MAX_PROCESS_INFO, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id(0, pid, MAX_PROCESS_INFO, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id(0x1, NULL, MAX_PROCESS_INFO, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id(0x1, pid, MAX_PROCESS_INFO + 1, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id(0x1, pid, 0, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id(0x1, pid, -1, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id(0x1, pid, MAX_PROCESS_INFO, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id(0x1, pid, 1, &ret_num), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id(-1, pid, MAX_PROCESS_INFO, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id(0, pid, MAX_PROCESS_INFO, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id(0x1, NULL, MAX_PROCESS_INFO, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id(0x1, pid, MAX_PROCESS_INFO + 1, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id(0x1, pid, 0, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id(0x1, pid, -1, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// test common buffer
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

	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)in_buf.share_id, pid, 1, &ret_num), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(ret_num, 1);
	ASSERT_EQ(pid[0], getpid());
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)in_buf.share_id, pid, MAX_PROCESS_INFO, &ret_num), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(ret_num, 1);
	ASSERT_EQ(pid[0], getpid());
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
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)out_buf.share_id, pid, 1, &ret_num), 0);
	ASSERT_EQ(ret_num, 1);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)out_buf.share_id, pid, MAX_PROCESS_INFO, &ret_num), 0);
	ASSERT_EQ(ret_num, 1);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)in_buf.share_id, pid, 1, &ret_num), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(ret_num, 1);
	ASSERT_EQ(pid[0], getpid());
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)in_buf.share_id, pid, MAX_PROCESS_INFO, &ret_num), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(ret_num, 1);
	ASSERT_EQ(pid[0], getpid());

	ret_num = 0;
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)in_buf.share_id, pid, 1, &ret_num), 0);
	printf("the pid is %d\n", pid[0]);
	ASSERT_EQ(ret_num, 0);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)in_buf.share_id, pid, MAX_PROCESS_INFO, &ret_num), 0);
	ASSERT_EQ(ret_num, 0);

	//test graph buffer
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
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)graph_outbuf.share_id[i], pid, 1, &ret_num), 0);
		ASSERT_EQ(ret_num, 1);
		ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)graph_outbuf.share_id[i], pid, MAX_PROCESS_INFO, &ret_num), 0);
		ASSERT_EQ(ret_num, 1);
	}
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
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)graph_buf.share_id[i], pid, 1, &ret_num), 0);
		ASSERT_EQ(ret_num, 0);
		ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)graph_buf.share_id[i], pid, MAX_PROCESS_INFO, &ret_num), 0);
		ASSERT_EQ(ret_num, 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)in_buf.share_id, pid, 1, &ret_num), HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)in_buf.share_id, pid, MAX_PROCESS_INFO, &ret_num), HB_MEM_ERR_MODULE_NOT_FOUND);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)graph_buf.share_id[i], pid, 1, &ret_num), HB_MEM_ERR_MODULE_NOT_FOUND);
		ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)graph_buf.share_id[i], pid, MAX_PROCESS_INFO, &ret_num), HB_MEM_ERR_MODULE_NOT_FOUND);
	}

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id(-1, pid, MAX_PROCESS_INFO, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id(0, pid, MAX_PROCESS_INFO, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id(0x1, NULL, MAX_PROCESS_INFO, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id(0x1, pid, MAX_PROCESS_INFO + 1, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id(0x1, pid, 0, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id(0x1, pid, -1, &ret_num), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id(0x1, pid, MAX_PROCESS_INFO, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// test common buffer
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

	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)in_buf.share_id, pid, 1, &ret_num), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(ret_num, 1);
	ASSERT_EQ(pid[0], getpid());
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)in_buf.share_id, pid, MAX_PROCESS_INFO, &ret_num), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(ret_num, 1);
	ASSERT_EQ(pid[0], getpid());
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
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)out_buf.share_id, pid, 1, &ret_num), 0);
	ASSERT_EQ(ret_num, 1);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)out_buf.share_id, pid, MAX_PROCESS_INFO, &ret_num), 0);
	ASSERT_EQ(ret_num, 1);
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
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)in_buf.share_id, pid, 1, &ret_num), 0);
	ASSERT_EQ(ret_num, 0);
	ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)in_buf.share_id, pid, MAX_PROCESS_INFO, &ret_num), 0);
	ASSERT_EQ(ret_num, 0);

	//test graph buffer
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
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)graph_outbuf.share_id[i], pid, 1, &ret_num), 0);
		ASSERT_EQ(ret_num, 1);
		ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)graph_outbuf.share_id[i], pid, MAX_PROCESS_INFO, &ret_num), 0);
		ASSERT_EQ(ret_num, 1);
	}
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
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)graph_buf.share_id[i], pid, 1, &ret_num), 0);
		ASSERT_EQ(ret_num, 0);
		ASSERT_EQ(hb_mem_get_buffer_process_info_with_share_id((uint64_t)graph_buf.share_id[i], pid, MAX_PROCESS_INFO, &ret_num), 0);
		ASSERT_EQ(ret_num, 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_get_consume_info) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	int32_t fd, i;
	int32_t share_consume_cnt;
	hb_mem_common_buf_t com_buf = { 0, };
	hb_mem_graphic_buf_t graph_buf = { 0, };
	hb_mem_common_buf_t out_buf[50];

	share_consume_cnt = 0;
	// test before open
	fd = -1;
	ASSERT_EQ(hb_mem_get_consume_info(fd, &share_consume_cnt), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	ASSERT_EQ(hb_mem_get_consume_info(fd, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_consume_info(fd, &share_consume_cnt), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_consume_info(fd, &share_consume_cnt), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_consume_info(graph_buf.fd[i], &share_consume_cnt), (int32_t)0);
		ASSERT_EQ(share_consume_cnt, 0);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info(graph_buf.fd[0], &share_consume_cnt), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)0);
	ASSERT_EQ(share_consume_cnt, 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)0);
	ASSERT_EQ(share_consume_cnt, 0);
	for (i = 0; i < 50; i++) {
		ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf[i]), (int32_t)0);
		ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf[i]), (int32_t)0);
		ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)0);
		ASSERT_EQ(share_consume_cnt, i + 1);
		ASSERT_EQ(hb_mem_get_consume_info(out_buf[i].fd, &share_consume_cnt), (int32_t)0);
		ASSERT_EQ(share_consume_cnt, i + 1);
	}
	for (i = 0; i < 50; i++) {
		ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf[i].fd), 0);
		ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)0);
		ASSERT_EQ(share_consume_cnt, 49 - i);
		ASSERT_EQ(hb_mem_get_consume_info(out_buf[i].fd, &share_consume_cnt), (int32_t)0);
		ASSERT_EQ(share_consume_cnt, 49 - i);
		ASSERT_EQ(hb_mem_free_buf(out_buf[i].fd), 0);
	}
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)HB_MEM_ERR_INVALID_FD);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test module open again
	ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_consume_info(graph_buf.fd[i], &share_consume_cnt), (int32_t)0);
		ASSERT_EQ(share_consume_cnt, 0);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info(graph_buf.fd[0], &share_consume_cnt), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)0);
	ASSERT_EQ(share_consume_cnt, 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)HB_MEM_ERR_INVALID_FD);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	fd = -1;
	ASSERT_EQ(hb_mem_get_consume_info(fd, &share_consume_cnt), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	ASSERT_EQ(hb_mem_get_consume_info(fd, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_consume_info(fd, &share_consume_cnt), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_consume_info(fd, &share_consume_cnt), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_consume_info(graph_buf.fd[i], &share_consume_cnt), (int32_t)0);
		ASSERT_EQ(share_consume_cnt, 0);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info(graph_buf.fd[0], &share_consume_cnt), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)0);
	ASSERT_EQ(share_consume_cnt, 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)0);
	ASSERT_EQ(share_consume_cnt, 0);
	for (i = 0; i < 50; i++) {
		ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf[i]), (int32_t)0);
		ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf[i]), (int32_t)0);
		ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)0);
		ASSERT_EQ(share_consume_cnt, i + 1);
		ASSERT_EQ(hb_mem_get_consume_info(out_buf[i].fd, &share_consume_cnt), (int32_t)0);
		ASSERT_EQ(share_consume_cnt, i + 1);
	}
	for (i = 0; i < 50; i++) {
		ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf[i].fd), 0);
		ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)0);
		ASSERT_EQ(share_consume_cnt, 49 - i);
		ASSERT_EQ(hb_mem_get_consume_info(out_buf[i].fd, &share_consume_cnt), (int32_t)0);
		ASSERT_EQ(share_consume_cnt, 49 - i);
		ASSERT_EQ(hb_mem_free_buf(out_buf[i].fd), 0);
	}
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)HB_MEM_ERR_INVALID_FD);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test module open again
	ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_consume_info(graph_buf.fd[i], &share_consume_cnt), (int32_t)0);
		ASSERT_EQ(share_consume_cnt, 0);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info(graph_buf.fd[0], &share_consume_cnt), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)0);
	ASSERT_EQ(share_consume_cnt, 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)HB_MEM_ERR_INVALID_FD);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_wait_consume_status) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	int32_t fd, i;
	int32_t share_consume_cnt = 0;
	int64_t timeout = 0;
	hb_mem_common_buf_t com_buf = { 0, };
	hb_mem_common_buf_t out_buf = { 0, };
	hb_mem_graphic_buf_t graph_buf = { 0, };
	hb_mem_graphic_buf_t graph_outbuf = { 0, };
	//hb_mem_common_buf_t out_buf[50];

	share_consume_cnt = 0;
	// test before open
	fd = -1;
	ASSERT_EQ(hb_mem_wait_consume_status(fd, share_consume_cnt, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	share_consume_cnt = -1;
	ASSERT_EQ(hb_mem_wait_consume_status(fd, share_consume_cnt, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	share_consume_cnt = 0;
	ASSERT_EQ(hb_mem_wait_consume_status(fd, share_consume_cnt, timeout), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_wait_consume_status(fd, share_consume_cnt, timeout), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_consume_status(graph_buf.fd[0], share_consume_cnt, timeout), (int32_t)0);
	ASSERT_EQ(hb_mem_import_graph_buf(&graph_buf, &graph_outbuf), (int32_t)0);
	ASSERT_EQ(hb_mem_wait_consume_status(graph_outbuf.fd[0], share_consume_cnt, timeout), (int32_t)0);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_outbuf), (int32_t)0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		timeout = 0;
		share_consume_cnt = 0;
		ASSERT_EQ(hb_mem_wait_consume_status(graph_buf.fd[i], share_consume_cnt, timeout),
			(int32_t)HB_MEM_ERR_WAIT_SHARE_FAILURE);
		share_consume_cnt = 1;
		ASSERT_EQ(hb_mem_wait_consume_status(graph_buf.fd[i], share_consume_cnt, timeout),
			(int32_t)0);
		share_consume_cnt = 2;
		ASSERT_EQ(hb_mem_wait_consume_status(graph_buf.fd[i], share_consume_cnt, timeout),
			(int32_t)0);
		share_consume_cnt = 0;
		timeout = 10;
		ASSERT_EQ(hb_mem_wait_consume_status(graph_buf.fd[i], share_consume_cnt, timeout),
			(int32_t)HB_MEM_ERR_TIMEOUT);
	}
	ASSERT_EQ(hb_mem_dec_consume_cnt(graph_buf.fd[0]), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_outbuf.fd[0]), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_consume_status(fd, share_consume_cnt, timeout), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout), (int32_t)0);
	ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout), (int32_t)0);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
	timeout = 0;
	share_consume_cnt = 0;
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_WAIT_SHARE_FAILURE);
	share_consume_cnt = 1;
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout), (int32_t)0);
	share_consume_cnt = 2;
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout), (int32_t)0);
	share_consume_cnt = 0;
	timeout = 10;
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_TIMEOUT);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), 0);
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout), (int32_t)0);
	ASSERT_EQ(hb_mem_wait_consume_status(out_buf.fd, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_INVALID_FD);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test module open again
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_consume_status(graph_buf.fd[0], share_consume_cnt, timeout), (int32_t)0);
	ASSERT_EQ(hb_mem_import_graph_buf(&graph_buf, &graph_outbuf), (int32_t)0);
	ASSERT_EQ(hb_mem_wait_consume_status(graph_outbuf.fd[0], share_consume_cnt, timeout), (int32_t)0);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_outbuf), (int32_t)0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		timeout = 0;
		share_consume_cnt = 0;
		ASSERT_EQ(hb_mem_wait_consume_status(graph_buf.fd[i], share_consume_cnt, timeout),
			(int32_t)HB_MEM_ERR_WAIT_SHARE_FAILURE);
		share_consume_cnt = 1;
		ASSERT_EQ(hb_mem_wait_consume_status(graph_buf.fd[i], share_consume_cnt, timeout),
			(int32_t)0);
		share_consume_cnt = 2;
		ASSERT_EQ(hb_mem_wait_consume_status(graph_buf.fd[i], share_consume_cnt, timeout),
			(int32_t)0);
		share_consume_cnt = 0;
		timeout = 10;
		ASSERT_EQ(hb_mem_wait_consume_status(graph_buf.fd[i], share_consume_cnt, timeout),
			(int32_t)HB_MEM_ERR_TIMEOUT);
	}
	ASSERT_EQ(hb_mem_dec_consume_cnt(graph_buf.fd[0]), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_outbuf.fd[0]), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_INVALID_FD);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout), (int32_t)0);

	ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout), (int32_t)0);

	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
	timeout = 0;
	share_consume_cnt = 0;
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_WAIT_SHARE_FAILURE);
	share_consume_cnt = 1;
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout), (int32_t)0);
	share_consume_cnt = 2;
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout), (int32_t)0);
	share_consume_cnt = 0;
	timeout = 10;
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_TIMEOUT);

	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), 0);
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout), (int32_t)0);

	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout), (int32_t)0);
	ASSERT_EQ(hb_mem_wait_consume_status(out_buf.fd, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_INVALID_FD);

	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_INVALID_FD);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_get_consume_info_with_vaddr) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	int32_t i;
	uint64_t virt_addr;
	int32_t share_consume_cnt;
	hb_mem_common_buf_t com_buf = { 0, };
	hb_mem_graphic_buf_t graph_buf = { 0, };
	hb_mem_common_buf_t out_buf[50];

	share_consume_cnt = 0;
	// test before open
	virt_addr = 0;
	ASSERT_EQ(hb_mem_get_consume_info_with_vaddr(virt_addr, &share_consume_cnt), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	ASSERT_EQ(hb_mem_get_consume_info_with_vaddr(virt_addr, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_consume_info_with_vaddr(virt_addr, &share_consume_cnt), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_consume_info_with_vaddr(virt_addr, &share_consume_cnt), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_buf.virt_addr[i], &share_consume_cnt), (int32_t)0);
		ASSERT_EQ(share_consume_cnt, 0);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_buf.virt_addr[0], &share_consume_cnt),
		(int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_consume_cnt), (int32_t)0);
	ASSERT_EQ(share_consume_cnt, 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_consume_cnt),
		(int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_consume_cnt), (int32_t)0);
	ASSERT_EQ(share_consume_cnt, 0);
	for (i = 0; i < 50; i++) {
		ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf[i]), (int32_t)0);
		ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf[i]), (int32_t)0);
		ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_consume_cnt), (int32_t)0);
		ASSERT_EQ(share_consume_cnt, i + 1);
		ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)out_buf[i].virt_addr, &share_consume_cnt), (int32_t)0);
		ASSERT_EQ(share_consume_cnt, i + 1);
	}
	for (i = 0; i < 50; i++) {
		ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf[i].fd), 0);
		ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_consume_cnt), (int32_t)0);
		ASSERT_EQ(share_consume_cnt, 49 - i);
		ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)out_buf[i].virt_addr, &share_consume_cnt), (int32_t)0);
		ASSERT_EQ(share_consume_cnt, 49 - i);
		ASSERT_EQ(hb_mem_free_buf(out_buf[i].fd), 0);
	}
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_consume_cnt),
		(int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test module open again
	ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_consume_cnt),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_consume_cnt),
		(int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_buf.virt_addr[i], &share_consume_cnt), (int32_t)0);
		ASSERT_EQ(share_consume_cnt, 0);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_buf.virt_addr[0], &share_consume_cnt),
		(int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_consume_cnt), (int32_t)0);
	ASSERT_EQ(share_consume_cnt, 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_consume_cnt),
		(int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_consume_cnt),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_wait_consume_status_with_vaddr) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 64; // 4k
	uint64_t virt_addr;
	int32_t share_consume_cnt = 0;
	int32_t i;
	int64_t timeout = 0;
	hb_mem_common_buf_t com_buf = { 0, };
	hb_mem_common_buf_t out_buf = { 0, };
	hb_mem_graphic_buf_t graph_buf = { 0, };
	hb_mem_graphic_buf_t graph_outbuf = { 0, };
	//hb_mem_common_buf_t out_buf[50];

	share_consume_cnt = 0;
	// test before open
	virt_addr = 0;
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr(virt_addr, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	share_consume_cnt = -1;
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr(virt_addr, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	share_consume_cnt = 0;
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr(virt_addr, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr(virt_addr, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_consume_status(graph_buf.fd[0], share_consume_cnt, timeout), (int32_t)0);
	ASSERT_EQ(hb_mem_import_graph_buf(&graph_buf, &graph_outbuf), (int32_t)0);
	ASSERT_EQ(hb_mem_wait_consume_status(graph_outbuf.fd[0], share_consume_cnt, timeout), (int32_t)0);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_outbuf), (int32_t)0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		timeout = 0;
		share_consume_cnt = 0;
		ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_buf.virt_addr[i], share_consume_cnt, timeout),
			(int32_t)HB_MEM_ERR_WAIT_SHARE_FAILURE);
		share_consume_cnt = 1;
		ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_buf.virt_addr[i], share_consume_cnt, timeout),
			(int32_t)0);
		share_consume_cnt = 2;
		ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_buf.virt_addr[i], share_consume_cnt, timeout),
			(int32_t)0);
		share_consume_cnt = 0;
		timeout = 10;
		ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_buf.virt_addr[i], share_consume_cnt, timeout),
			(int32_t)HB_MEM_ERR_TIMEOUT);
	}
	ASSERT_EQ(hb_mem_dec_consume_cnt(graph_buf.fd[0]), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_outbuf.fd[0]), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr(virt_addr, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)0);
	ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)0);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
	timeout = 0;
	share_consume_cnt = 0;
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_WAIT_SHARE_FAILURE);
	share_consume_cnt = 1;
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)0);
	share_consume_cnt = 2;
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)0);
	share_consume_cnt = 0;
	timeout = 10;
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_TIMEOUT);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), 0);
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)0);
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)out_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test module open again
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_consume_status(graph_buf.fd[0], share_consume_cnt, timeout), (int32_t)0);
	ASSERT_EQ(hb_mem_import_graph_buf(&graph_buf, &graph_outbuf), (int32_t)0);
	ASSERT_EQ(hb_mem_wait_consume_status(graph_outbuf.fd[0], share_consume_cnt, timeout), (int32_t)0);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_outbuf), (int32_t)0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		timeout = 0;
		share_consume_cnt = 0;
		ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_buf.virt_addr[i], share_consume_cnt, timeout),
			(int32_t)HB_MEM_ERR_WAIT_SHARE_FAILURE);
		share_consume_cnt = 1;
		ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_buf.virt_addr[i], share_consume_cnt, timeout),
			(int32_t)0);
		share_consume_cnt = 2;
		ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_buf.virt_addr[i], share_consume_cnt, timeout),
			(int32_t)0);
		share_consume_cnt = 0;
		timeout = 10;
		ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_buf.virt_addr[i], share_consume_cnt, timeout),
			(int32_t)HB_MEM_ERR_TIMEOUT);
	}
	ASSERT_EQ(hb_mem_dec_consume_cnt(graph_buf.fd[0]), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_outbuf.fd[0]), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout), (int32_t)0);

	ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout), (int32_t)0);

	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
	timeout = 0;
	share_consume_cnt = 0;
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_WAIT_SHARE_FAILURE);
	share_consume_cnt = 1;
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)0);
	share_consume_cnt = 2;
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)0);
	share_consume_cnt = 0;
	timeout = 10;
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_TIMEOUT);

	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), 0);
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)0);

	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)0);
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)out_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_get_buf_type_with_vaddr) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 64; // 4k
	uint64_t virt_addr, total_size;
	int32_t i, j;
	hb_mem_buffer_type_t type;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_group_t graph_group = {0, };
	uint32_t bitmap = 0xFF;
	int32_t g_w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t g_h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t g_format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t g_stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t g_vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t g_flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	// test before open
	virt_addr = 0ULL;
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr(virt_addr, &type), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1ULL;
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr(virt_addr, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr(virt_addr, &type), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr(virt_addr, &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test uncontiguous graph informations
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] + 1, &type), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] - 1, &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);
		ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] + graph_buf.size[i], &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[0], &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test contiguous graph informations
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	total_size = graph_buf.size[0] + graph_buf.size[1] + graph_buf.size[2];
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] + 1, &type), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] + total_size, &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[0], &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test common informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr, &type), (int32_t)0);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr, &type), (int32_t)0);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr + 1, &type), (int32_t)0);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr - 1, &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr + com_buf.size, &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr, &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	//test graphic buffer group
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			g_w[i] = 1280;
			g_h[i] = 720;
			g_format[i] = MEM_PIX_FMT_NV12;
			g_flags[i] = HB_MEM_USAGE_PRIV_HEAP_DMA | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
			g_stride[i] = 0;
			g_vstride[i] = 0;
		}
	}
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(g_w, g_h, g_format, g_flags, g_stride, g_vstride, &graph_group, bitmap),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			for (j = 0; j < graph_group.graph_group[i].plane_cnt; j++) {
				ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_group.graph_group[i].virt_addr[j], &type), (int32_t)0);
				ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC_GROUP);
				ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_group.graph_group[i].virt_addr[j] + 1, &type), (int32_t)0);
				ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC_GROUP);
			}
		}
	}
	ASSERT_EQ(hb_mem_free_buf(graph_group.graph_group[0].fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_group.graph_group[0].virt_addr[0], &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[0], &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr, &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr, &type), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	virt_addr = 0ULL;
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr(virt_addr, &type), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1ULL;
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr(virt_addr, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr(virt_addr, &type), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr(virt_addr, &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test uncontiguous graph informations
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] + 1, &type), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] - 1, &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);
		ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] + graph_buf.size[i], &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[0], &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test contiguous graph informations
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	total_size = graph_buf.size[0] + graph_buf.size[1] + graph_buf.size[2];
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] + 1, &type), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] + total_size, &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[0], &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test common informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr, &type), (int32_t)0);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr, &type), (int32_t)0);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr + 1, &type), (int32_t)0);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr - 1, &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr + com_buf.size, &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr, &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[0], &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr, &type), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr, &type), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_get_buf_type_and_buf_with_vaddr) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 64; // 4k
	uint64_t virt_addr, total_size;
	int32_t i;
	hb_mem_buffer_type_t type;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t com_outbuf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t graph_outbuf = {0, };

	// test before open
	virt_addr = 0ULL;
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr(virt_addr, NULL, NULL, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr(virt_addr, &type, NULL, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr(virt_addr, NULL, &com_outbuf, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr(virt_addr, NULL, NULL, &graph_outbuf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr(virt_addr, &type, &com_outbuf, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr(virt_addr, NULL, &com_outbuf, &graph_outbuf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr(virt_addr, &type, NULL, &graph_outbuf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr(virt_addr, &type, &com_outbuf, &graph_outbuf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1ULL;
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr(virt_addr, NULL, NULL, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr(virt_addr, &type, NULL, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr(virt_addr, NULL, &com_outbuf, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr(virt_addr, NULL, NULL, &graph_outbuf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr(virt_addr, NULL, &com_outbuf, &graph_outbuf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr(virt_addr, &type, &com_outbuf, NULL), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr(virt_addr, &type, NULL, &graph_outbuf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr(virt_addr, &type, &com_outbuf, &graph_outbuf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr(virt_addr, &type, &com_outbuf, &graph_outbuf), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test uncontiguous graph informations
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_outbuf, &graph_outbuf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_outbuf, &graph_outbuf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i] + 1, &type, &com_outbuf, &graph_outbuf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i] - 1, &type, &com_outbuf, &graph_outbuf), (int32_t)HB_MEM_ERR_INVALID_VADDR);
		ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i] + graph_buf.size[i], &type, &com_outbuf, &graph_outbuf), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], &type, &com_outbuf, &graph_outbuf), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test contiguous graph informations
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	total_size = graph_buf.size[0] + graph_buf.size[1] + graph_buf.size[2];
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_outbuf, &graph_outbuf), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		compare_get_graphic_buf(&graph_buf, &graph_outbuf, graph_outbuf.plane_cnt);
		ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_outbuf, &graph_outbuf), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		compare_get_graphic_buf(&graph_buf, &graph_outbuf, graph_outbuf.plane_cnt);
		ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i] + 1, &type, &com_outbuf, &graph_outbuf), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		compare_get_graphic_buf(&graph_buf, &graph_outbuf, graph_outbuf.plane_cnt);
		ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i] + total_size, &type, &com_outbuf, &graph_outbuf), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], &type, &com_outbuf, &graph_outbuf), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test common informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_outbuf, &graph_outbuf), (int32_t)0);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);
	compare_get_common_buf(&com_buf, &com_outbuf);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_outbuf, &graph_outbuf), (int32_t)0);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);
	compare_get_common_buf(&com_buf, &com_outbuf);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr + 1, &type, &com_outbuf, &graph_outbuf), (int32_t)0);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);
	compare_get_common_buf(&com_buf, &com_outbuf);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_outbuf, NULL), (int32_t)0);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);
	compare_get_common_buf(&com_buf, &com_outbuf);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr - 1, &type, &com_outbuf, &graph_outbuf), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr + com_buf.size, &type, &com_outbuf, &graph_outbuf), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_outbuf, &graph_outbuf), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], &type, &com_outbuf, &graph_outbuf), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_outbuf, &graph_outbuf), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_outbuf, &graph_outbuf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

/************************************************************************************
**********************************memory share interface*****************************
*************************************************************************************/
TEST_F(MemApiTest, test_hb_mem_import_com_buf_invalid_parameter) {
	uint64_t size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t tmp_buf = {0, };

	// test before open
	ASSERT_EQ(hb_mem_import_com_buf(NULL, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// test invalid informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
#if 0
	tmp_buf = in_buf;
	tmp_buf.fd = -1;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
#endif
	tmp_buf = in_buf;
	tmp_buf.share_id = 0;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	tmp_buf = in_buf;
	tmp_buf.size = 0;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	tmp_buf = in_buf;
	tmp_buf.size = in_buf.size + 1;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	tmp_buf = in_buf;
	tmp_buf.flags = HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
#if 0
	tmp_buf = in_buf;
	tmp_buf.virt_addr = NULL;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
#endif
	tmp_buf = in_buf;
	tmp_buf.phys_addr = 0;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	tmp_buf = in_buf;
	tmp_buf.phys_addr = in_buf.phys_addr + 1;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	tmp_buf = in_buf;
	tmp_buf.phys_addr = -1;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	tmp_buf = in_buf;
	tmp_buf.offset  = tmp_buf.size;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_import_com_buf(NULL, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// test invalid informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
#if 0
	tmp_buf = in_buf;
	tmp_buf.fd = -1;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
#endif
	tmp_buf = in_buf;
	tmp_buf.share_id = 0;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	tmp_buf = in_buf;
	tmp_buf.size = 0;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	tmp_buf = in_buf;
	tmp_buf.size = in_buf.size + 1;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	tmp_buf = in_buf;
	tmp_buf.flags = HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
#if 0
	tmp_buf = in_buf;
	tmp_buf.virt_addr = NULL;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
#endif
	tmp_buf = in_buf;
	tmp_buf.phys_addr = 0;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	tmp_buf = in_buf;
	tmp_buf.phys_addr = in_buf.phys_addr + 1;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	tmp_buf = in_buf;
	tmp_buf.phys_addr = -1;
	ASSERT_EQ(hb_mem_import_com_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_import_com_buf_internal_thread) {
	uint64_t size = 1024 * 4; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t out_buf2 = {0, };
	hb_mem_common_buf_t in_info = {0, };
	hb_mem_common_buf_t out_info = {0, };

	printf("%s [%d:%d] Start test case 1.\n", TAG, getpid(), getppid());
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(in_buf.fd, &in_info), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test import operation
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)0);
	compare_import_common_buf(&in_buf, &out_buf);

	// free previous buffer
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
	// get new com info
	ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_info), (int32_t)0);
	compare_get_common_buf(&out_buf, &out_info);

	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test open module again
	printf("%s [%d:%d] Start test case 2.\n", TAG, getpid(), getppid());
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	printf("%s [%d:%d] Import first.\n", TAG, getpid(), getppid());

	in_buf.offset = in_buf.size/2;
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)0);
	compare_import_common_buf(&in_buf, &out_buf);
	printf("%s [%d:%d] Import Second.\n", TAG, getpid(), getppid());
	in_buf.offset = in_buf.size/3;
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf2), (int32_t)0);
	compare_import_common_buf(&in_buf, &out_buf2);

	ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf2.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test open module again
	printf("%s [%d:%ld] Start test case 3.\n", TAG, getpid(), gettid());
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	printf("%s [%d:%ld] Import first.\n", TAG, getpid(), gettid());
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)0);
	compare_import_common_buf(&in_buf, &out_buf);
	printf("%s [%d:%ld] Import Second.\n", TAG, getpid(), gettid());
	ASSERT_EQ(hb_mem_import_com_buf(&out_buf, &out_buf2), (int32_t)0);
	compare_import_common_buf(&out_buf, &out_buf2);

	ASSERT_EQ(hb_mem_free_buf(out_buf2.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_import_graph_buf_invalid_parameters) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	int32_t planes, i;
	size_t luma_size, chroma_size, total_size;
	hb_mem_graphic_buf_t in_buf = {0, };
	hb_mem_graphic_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t tmp_buf = {0, };

	// test before open
	ASSERT_EQ(hb_mem_import_graph_buf(NULL, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_import_graph_buf(&in_buf, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_import_graph_buf(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_import_graph_buf(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// test invalid informations for uncontiguous buffer
	for (format = MEM_PIX_FMT_RGB565; format <= MEM_PIX_FMT_RAW24; format++) {
		printf("%s [%d:%ld] Start Test format %d for uncontiguous buffer.\n", TAG, getpid(), gettid(), format);
		flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &in_buf),
			(int32_t)0);
		if ((format >= MEM_PIX_FMT_YUV420P) && (format <= MEM_PIX_FMT_YUV400)) {
			ASSERT_EQ(get_ycbcr_info(w, h, format, stride, vstride, &planes,
				&luma_size, &chroma_size, &total_size), 0);
		} else if ((format >= MEM_PIX_FMT_RGB565) && (format <= MEM_PIX_FMT_NV21)){
			ASSERT_EQ(get_rgb_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		} else {
			ASSERT_EQ(get_raw_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		}
		tmp_buf = in_buf;
		tmp_buf.width = 0;
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		tmp_buf = in_buf;
		tmp_buf.height = 0;
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		tmp_buf = in_buf;
		tmp_buf.format = MEM_PIX_FMT_NONE;
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		tmp_buf = in_buf;
		tmp_buf.format = MEM_PIX_FMT_TOTAL;
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		tmp_buf = in_buf;
		tmp_buf.stride = 1;
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		tmp_buf = in_buf;
		tmp_buf.vstride = 1;
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		tmp_buf = in_buf;
		tmp_buf.plane_cnt = planes - 1;
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		tmp_buf = in_buf;
		tmp_buf.plane_cnt = planes + 1;
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		tmp_buf = in_buf;
		tmp_buf.plane_cnt = MAX_GRAPHIC_BUF_COMP + 1;
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		tmp_buf = in_buf;
		tmp_buf.flags = 0;
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

		tmp_buf = in_buf;
		tmp_buf.offset[0] = tmp_buf.size[0];
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

		for (i = 0; i < planes; i++) {
#if 0
			tmp_buf = in_buf;
			tmp_buf.virt_addr[i] = NULL;
			ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
#endif
			tmp_buf = in_buf;
			tmp_buf.phys_addr[i] = 0ULL;
			ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
			tmp_buf = in_buf;
			tmp_buf.phys_addr[i] = in_buf.phys_addr[i] - 1;
			ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
#if 0
			tmp_buf = in_buf;
			tmp_buf.fd[i] = -1;
			ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
#endif
			tmp_buf = in_buf;
			tmp_buf.share_id[i] = 0;
			ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
			tmp_buf = in_buf;
			tmp_buf.size[i] = 0;
			ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
			tmp_buf = in_buf;
			tmp_buf.is_contig = in_buf.is_contig == 1 ? 0 : 1;
			ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		}
		ASSERT_EQ(hb_mem_free_buf(in_buf.fd[0]), (int32_t)0);
	}

	// test invalid informations for contiguous buffer
	for (format = MEM_PIX_FMT_RGB565; format <= MEM_PIX_FMT_RAW24; format++) {
		printf("%s [%d:%ld] Start Test format %d for contiguous buffer.\n", TAG, getpid(), gettid(), format);
		flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
				HB_MEM_USAGE_CACHED | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &in_buf),
			(int32_t)0);
		ASSERT_EQ(in_buf.is_contig, 1);
		if ((format >= MEM_PIX_FMT_YUV420P) && (format <= MEM_PIX_FMT_YUV400)) {
			ASSERT_EQ(get_ycbcr_info(w, h, format, stride, vstride, &planes,
				&luma_size, &chroma_size, &total_size), 0);
		} else if ((format >= MEM_PIX_FMT_RGB565) && (format <= MEM_PIX_FMT_NV21)){
			ASSERT_EQ(get_rgb_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		} else {
			ASSERT_EQ(get_raw_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		}
		tmp_buf = in_buf;
		tmp_buf.width = 0;
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		tmp_buf = in_buf;
		tmp_buf.height = 0;
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		tmp_buf = in_buf;
		tmp_buf.format = MEM_PIX_FMT_NONE;
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		tmp_buf = in_buf;
		tmp_buf.format = MEM_PIX_FMT_TOTAL;
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		tmp_buf = in_buf;
		tmp_buf.stride = 1;
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		tmp_buf = in_buf;
		tmp_buf.vstride = 1;
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		tmp_buf = in_buf;
		tmp_buf.plane_cnt = planes - 1;
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		tmp_buf = in_buf;
		tmp_buf.plane_cnt = planes + 1;
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		tmp_buf = in_buf;
		tmp_buf.plane_cnt = MAX_GRAPHIC_BUF_COMP + 1;
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		tmp_buf = in_buf;
		tmp_buf.flags = 0;
		ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

		for (i = 0; i < planes; i++) {
#if 0
			tmp_buf = in_buf;
			tmp_buf.virt_addr[i] = NULL;
			ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
#endif
			tmp_buf = in_buf;
			tmp_buf.phys_addr[i] = 0ULL;
			ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
			tmp_buf = in_buf;
			tmp_buf.phys_addr[i] = in_buf.phys_addr[i] - 1;
			ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
#if 0
			tmp_buf = in_buf;
			if (in_buf.is_contig != 0) {
				tmp_buf.fd[0] = -1;
			} else {
				tmp_buf.fd[i] = -1;
			}
			ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
#endif
			tmp_buf = in_buf;
			if (in_buf.is_contig != 0) {
				tmp_buf.share_id[0] = -1;
			} else {
				tmp_buf.share_id[i] = -1;
			}
			ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
			tmp_buf = in_buf;
			tmp_buf.size[i] = 0;
			ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
			tmp_buf = in_buf;
			tmp_buf.is_contig = in_buf.is_contig == 1 ? 0 : 1;
			ASSERT_EQ(hb_mem_import_graph_buf(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
		}
		ASSERT_EQ(hb_mem_free_buf(in_buf.fd[0]), (int32_t)0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_import_graph_buf(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_import_graph_buf_internal_thread) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	int32_t planes;
	size_t luma_size, chroma_size, total_size;
	hb_mem_graphic_buf_t in_buf = {0, };
	hb_mem_graphic_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t out_buf2 = {0, };
	hb_mem_graphic_buf_t in_info = {0, };
	hb_mem_graphic_buf_t out_info = {0, };

	// test internal-thread case 1
	for (format = MEM_PIX_FMT_RGB565; format <= MEM_PIX_FMT_RAW24; format++) {
		printf("%s [%d:%ld] Start Test format %d case 1.\n", TAG, getpid(), gettid(), format);
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &in_buf),
			(int32_t)0);
		if ((format >= MEM_PIX_FMT_YUV420P) && (format <= MEM_PIX_FMT_YUV400)) {
			ASSERT_EQ(get_ycbcr_info(w, h, format, stride, vstride, &planes,
				&luma_size, &chroma_size, &total_size), 0);
		} else if ((format >= MEM_PIX_FMT_RGB565) && (format <= MEM_PIX_FMT_NV21)){
			ASSERT_EQ(get_rgb_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		} else {
			ASSERT_EQ(get_raw_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		}
		ASSERT_EQ(hb_mem_get_graph_buf(in_buf.fd[0], &in_info), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		// test import operation
		ASSERT_EQ(hb_mem_import_graph_buf(&in_buf, &out_buf), (int32_t)0);
		compare_import_graphic_buf(&in_buf, &out_buf, planes);

		// free previous buffer
		ASSERT_EQ(hb_mem_free_buf(in_buf.fd[0]), 0);
		// get new com info
		ASSERT_EQ(hb_mem_get_graph_buf(out_buf.fd[0], &out_info), (int32_t)0);
		compare_get_graphic_buf(&out_buf, &out_info, planes);

		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(out_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		ASSERT_EQ(hb_mem_module_close(), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	}

	// test internal-thread case 2
	for (format = MEM_PIX_FMT_RGB565; format <= MEM_PIX_FMT_RAW24; format++) {
		// test open module again
		printf("%s [%d:%ld] Start Test format %d case 2.\n", TAG, getpid(), gettid(), format);
		ASSERT_EQ(hb_mem_import_graph_buf(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_import_graph_buf(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &in_buf),
			(int32_t)0);
		if ((format >= MEM_PIX_FMT_YUV420P) && (format <= MEM_PIX_FMT_YUV400)) {
			ASSERT_EQ(get_ycbcr_info(w, h, format, stride, vstride, &planes,
				&luma_size, &chroma_size, &total_size), 0);
		} else if ((format >= MEM_PIX_FMT_RGB565) && (format <= MEM_PIX_FMT_NV21)){
			ASSERT_EQ(get_rgb_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		} else {
			ASSERT_EQ(get_raw_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		printf("%s [%d:%ld] Import first.\n", TAG, getpid(), gettid());
		in_buf.offset[0] = in_buf.size[0]/2;
		in_buf.offset[1] = in_buf.size[1]/2;
		in_buf.offset[2] = in_buf.size[2]/2;
		ASSERT_EQ(hb_mem_import_graph_buf(&in_buf, &out_buf), (int32_t)0);
		compare_import_graphic_buf(&in_buf, &out_buf, planes);

		printf("%s [%d:%ld] Import Second.\n", TAG, getpid(), gettid());
		in_buf.offset[0] = in_buf.size[0]/3;
		in_buf.offset[1] = in_buf.size[1]/3;
		in_buf.offset[2] = in_buf.size[2]/3;
		ASSERT_EQ(hb_mem_import_graph_buf(&in_buf, &out_buf2), (int32_t)0);
		compare_import_graphic_buf(&in_buf, &out_buf2, planes);

		ASSERT_EQ(hb_mem_free_buf(in_buf.fd[0]), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(out_buf.fd[0]), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(out_buf2.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		ASSERT_EQ(hb_mem_module_close(), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	}

	// test internal-thread case 3
	for (format = MEM_PIX_FMT_RGB565; format <= MEM_PIX_FMT_RAW24; format++) {
		// test open module again
		printf("%s [%d:%ld] Start Test format %d case 3.\n", TAG, getpid(), gettid(), format);
		ASSERT_EQ(hb_mem_import_graph_buf(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_import_graph_buf(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &in_buf),
			(int32_t)0);
		if ((format >= MEM_PIX_FMT_YUV420P) && (format <= MEM_PIX_FMT_YUV400)) {
			ASSERT_EQ(get_ycbcr_info(w, h, format, stride, vstride, &planes,
				&luma_size, &chroma_size, &total_size), 0);
		} else if ((format >= MEM_PIX_FMT_RGB565) && (format <= MEM_PIX_FMT_NV21)){
			ASSERT_EQ(get_rgb_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		} else {
			ASSERT_EQ(get_raw_info(w, h, format, stride, vstride, &planes, &luma_size), 0);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		printf("%s [%d:%ld] Import first.\n", TAG, getpid(), gettid());
		ASSERT_EQ(hb_mem_import_graph_buf(&in_buf, &out_buf), (int32_t)0);
		compare_import_graphic_buf(&in_buf, &out_buf, planes);
		printf("%s [%d:%ld] Import Second.\n", TAG, getpid(), gettid());
		ASSERT_EQ(hb_mem_import_graph_buf(&out_buf, &out_buf2), (int32_t)0);
		compare_import_graphic_buf(&out_buf, &out_buf2, planes);
		ASSERT_EQ(hb_mem_free_buf(out_buf2.fd[0]), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(out_buf.fd[0]), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(in_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		ASSERT_EQ(hb_mem_module_close(), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	}

	// test after close
	ASSERT_EQ(hb_mem_import_graph_buf(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_inc_com_buf_consume_cnt_invalid_parameter) {
	uint64_t size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t tmp_buf = {0, };

	// test before open
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// test invalid informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)0);

	tmp_buf = in_buf;
	tmp_buf.share_id = 0;
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&tmp_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	tmp_buf = in_buf;
	tmp_buf.size = 0;
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&tmp_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	tmp_buf = in_buf;
	tmp_buf.phys_addr = 0;
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&tmp_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	tmp_buf = in_buf;
	tmp_buf.flags |= HB_MEM_USAGE_MEM_POOL;
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&tmp_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test invalid informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)0);

	tmp_buf = in_buf;
	tmp_buf.share_id = 0;
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&tmp_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	tmp_buf = in_buf;
	tmp_buf.size = 0;
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&tmp_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	tmp_buf = in_buf;
	tmp_buf.phys_addr = 0;
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&tmp_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_inc_com_buf_consume_cnt_internal_thread) {
	uint64_t size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t in_info = {0, };
	hb_mem_common_buf_t out_info = {0, };

	//1. first module open
	printf("%s [%d:%d] Start test case 1.\n", TAG, getpid(), getppid());
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(in_buf.fd, &in_info), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	//1.1 test after alloc
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&in_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(in_buf.fd), (int32_t)0);

	//1.2 test after import
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)0);
	compare_import_common_buf(&in_buf, &out_buf);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)0);

	//1.3 test after free previous buffer
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_info), (int32_t)0);
	compare_get_common_buf(&out_buf, &out_info);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)0);

	//1.4 test after free import buffer
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)HB_MEM_ERR_INVALID_FD);

	//1.5 test after module close
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//2. test open module again
	printf("%s [%d:%ld] Start test case 3.\n", TAG, getpid(), gettid());
	ASSERT_EQ(hb_mem_module_open(), 0);
	//2.1 test after module reopen
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)HB_MEM_ERR_INVALID_FD);

	//2.2 test after alloc com buf
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(in_buf.fd, &in_info), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&in_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(in_buf.fd), (int32_t)0);

	//2.3 test after import buffer
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)0);
	compare_import_common_buf(&in_buf, &out_buf);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)0);

	//2.4 test after free previous buffer
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_info), (int32_t)0);
	compare_get_common_buf(&out_buf, &out_info);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)0);

	//2.5 test after free import buffer
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)HB_MEM_ERR_INVALID_FD);

	//2.6 test after close
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_inc_graph_buf_consume_cnt_invalid_parameter) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t in_buf = {0, };
	hb_mem_graphic_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t tmp_buf = {0, };
	int32_t i;

	// test before open
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// test invalid informations
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &in_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_import_graph_buf(&in_buf, &out_buf), (int32_t)0);

	tmp_buf = in_buf;
	tmp_buf.share_id[0] = 0;
	for (i = 0; i < in_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&tmp_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	}
	tmp_buf = in_buf;
	tmp_buf.size[0] = 0;
	for (i = 0; i < in_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&tmp_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	}
	tmp_buf = in_buf;
	tmp_buf.phys_addr[0] = 0;
	for (i = 0; i < in_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&tmp_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	}

	tmp_buf = in_buf;
	tmp_buf.flags |= HB_MEM_USAGE_MEM_POOL;
	for (i = 0; i < in_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&tmp_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test invalid informations
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &in_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_import_graph_buf(&in_buf, &out_buf), (int32_t)0);

	tmp_buf = in_buf;
	tmp_buf.share_id[0] = 0;
	for (i = 0; i < in_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&tmp_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	}
	tmp_buf = in_buf;
	tmp_buf.size[0] = 0;
	for (i = 0; i < in_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&tmp_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	}
	tmp_buf = in_buf;
	tmp_buf.phys_addr[0] = 0;
	for (i = 0; i < in_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&tmp_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_inc_graph_buf_consume_cnt_internal_thread) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t in_buf = {0, };
	hb_mem_graphic_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t in_info = {0, };
	hb_mem_graphic_buf_t out_info = {0, };

	//1. first module open
	printf("%s [%d:%d] Start test case 1.\n", TAG, getpid(), getppid());
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &in_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf(in_buf.fd[0], &in_info), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	//1.1 test after alloc
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&in_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(in_buf.fd[0]), (int32_t)0);

	//1.2 test after import
	ASSERT_EQ(hb_mem_import_graph_buf(&in_buf, &out_buf), (int32_t)0);
	compare_import_graphic_buf(&in_buf, &out_buf, out_buf.plane_cnt);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd[0]), (int32_t)0);

	//1.3 test after free previous buffer
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd[0]), 0);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_get_graph_buf(out_buf.fd[0], &out_info), (int32_t)0);
	compare_get_graphic_buf(&out_buf, &out_info, out_info.plane_cnt);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd[0]), (int32_t)0);

	//1.4 test after free import buffer
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&out_buf), (int32_t)HB_MEM_ERR_INVALID_FD);

	//1.5 test after module close
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//2. test open module again
	printf("%s [%d:%ld] Start test case 3.\n", TAG, getpid(), gettid());
	ASSERT_EQ(hb_mem_module_open(), 0);
	//2.1 test after module reopen
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&out_buf), (int32_t)HB_MEM_ERR_INVALID_FD);

	//2.2 test after alloc com buf
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &in_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf(in_buf.fd[0], &in_info), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&in_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(in_buf.fd[0]), (int32_t)0);

	//2.3 test after import buffer
	ASSERT_EQ(hb_mem_import_graph_buf(&in_buf, &out_buf), (int32_t)0);
	compare_import_graphic_buf(&in_buf, &out_buf, out_buf.plane_cnt);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd[0]), (int32_t)0);

	//2.4 test after free previous buffer
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd[0]), 0);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_get_graph_buf(out_buf.fd[0], &out_info), (int32_t)0);
	compare_get_graphic_buf(&out_buf, &out_info, out_info.plane_cnt);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd[0]), (int32_t)0);

	//2.5 test after free import buffer
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&out_buf), (int32_t)HB_MEM_ERR_INVALID_FD);

	//2.6 test after close
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_dec_consume_cnt_invalid_parameter) {
	uint64_t size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	int32_t fd;

	//invalid parameter
	fd = -1;
	ASSERT_EQ(hb_mem_dec_consume_cnt(fd), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	ASSERT_EQ(hb_mem_dec_consume_cnt(fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(fd), (int32_t)HB_MEM_ERR_INVALID_FD);

	//test after alloc
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(in_buf.fd), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	//test after import
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	//test after free import buffer
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)HB_MEM_ERR_INVALID_FD);

	//test after free alloc buffer
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(in_buf.fd), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test after close
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(in_buf.fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	fd = -1;
	ASSERT_EQ(hb_mem_dec_consume_cnt(fd), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	ASSERT_EQ(hb_mem_dec_consume_cnt(fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(fd), (int32_t)HB_MEM_ERR_INVALID_FD);

	//test after alloc
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(in_buf.fd), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	//test after import
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	//test after free import buffer
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)HB_MEM_ERR_INVALID_FD);

	//test after free alloc buffer
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(in_buf.fd), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test after close
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(in_buf.fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_dec_consume_cnt_internal_thread) {
	uint64_t size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t in_info = {0, };
	hb_mem_common_buf_t out_info = {0, };

	//1. first module open
	printf("%s [%d:%d] Start test case 1.\n", TAG, getpid(), getppid());
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(in_buf.fd, &in_info), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	//1.1 test after alloc
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&in_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(in_buf.fd), (int32_t)0);

	//1.2 test after import
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)0);
	compare_import_common_buf(&in_buf, &out_buf);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)0);

	//1.3 test after free previous buffer
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(in_buf.fd), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_info), (int32_t)0);
	compare_get_common_buf(&out_buf, &out_info);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)0);

	//1.4 test after free import buffer
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)HB_MEM_ERR_INVALID_FD);

	//1.5 test after module close
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(in_buf.fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//2. test open module again
	printf("%s [%d:%ld] Start test case 3.\n", TAG, getpid(), gettid());
	ASSERT_EQ(hb_mem_module_open(), 0);
	//2.1 test after module reopen
	ASSERT_EQ(hb_mem_dec_consume_cnt(in_buf.fd), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)HB_MEM_ERR_INVALID_FD);

	//2.2 test after alloc com buf
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(in_buf.fd, &in_info), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&in_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(in_buf.fd), (int32_t)0);

	//2.3 test after import buffer
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)0);
	compare_import_common_buf(&in_buf, &out_buf);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)0);

	//2.4 test after free previous buffer
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(in_buf.fd), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_info), (int32_t)0);
	compare_get_common_buf(&out_buf, &out_info);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)0);

	//2.5 test after free import buffer
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)HB_MEM_ERR_INVALID_FD);

	//2.6 test after close
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(in_buf.fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_dec_consume_cnt_with_vaddr_invalid_parameter) {
	uint64_t size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	uint64_t vaddr;

	//invalid parameter
	vaddr = 0;
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr(vaddr), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	vaddr = 1;
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr(vaddr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr(vaddr), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	//test after alloc
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	//test after import
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)out_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	//test after free import buffer
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)out_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	//test after free alloc buffer
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test after close
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	vaddr = 0;
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr(vaddr), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	vaddr = 1;
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr(vaddr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr(vaddr), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	//test after alloc
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	//test after import
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)out_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	//test after free import buffer
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)out_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	//test after free alloc buffer
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test after close
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_dec_consume_cnt_with_vaddr_internal_thread) {
	uint64_t size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t in_info = {0, };
	hb_mem_common_buf_t out_info = {0, };

	//1. first module open
	printf("%s [%d:%d] Start test case 1.\n", TAG, getpid(), getppid());
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(in_buf.fd, &in_info), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	//1.1 test after alloc
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&in_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);

	//1.2 test after import
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)0);
	compare_import_common_buf(&in_buf, &out_buf);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)out_buf.virt_addr), (int32_t)0);

	//1.3 test after free previous buffer
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_info), (int32_t)0);
	compare_get_common_buf(&out_buf, &out_info);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)out_buf.virt_addr), (int32_t)0);

	//1.4 test after free import buffer
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)out_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	//1.5 test after module close
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)out_buf.virt_addr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//2. test open module again
	printf("%s [%d:%ld] Start test case 3.\n", TAG, getpid(), gettid());
	ASSERT_EQ(hb_mem_module_open(), 0);
	//2.1 test after module reopen
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)out_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	//2.2 test after alloc com buf
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(in_buf.fd, &in_info), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&in_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);

	//2.3 test after import buffer
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)0);
	compare_import_common_buf(&in_buf, &out_buf);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)out_buf.virt_addr), (int32_t)0);

	//2.4 test after free previous buffer
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_info), (int32_t)0);
	compare_get_common_buf(&out_buf, &out_info);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)out_buf.virt_addr), (int32_t)0);

	//2.5 test after free import buffer
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)out_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	//2.6 test after close
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)out_buf.virt_addr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

/************************************************************************************
**********************************memory pool interface******************************
*************************************************************************************/
TEST_F(MemApiTest, test_hb_mem_pool_create_invalid_parameter) {
	uint64_t size = 1024 * 1024 * 4; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };

	// test before open
	ASSERT_EQ(hb_mem_pool_create(0, flags, &pool), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_create(size, flags, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_pool_create(0, flags, &pool), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_create(size, flags, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// test output informations
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test allocation failure
	/* size = 1024 * 1024 * 4; // 4M
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);*/

	flags = HB_MEM_USAGE_CPU_READ_NEVER;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopn
	ASSERT_EQ(hb_mem_pool_create(0, flags, &pool), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_create(size, flags, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_pool_create(0, flags, &pool), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_create(size, flags, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// test output informations
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test allocation failure
	/* size = 1024 * 1024 * 4; // 4M
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0); */

	flags = HB_MEM_USAGE_CPU_READ_NEVER;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_pool_create_heap_flag) {
	uint64_t size = 1024 * 64; // 64K
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test dma heap type
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_HEAP_DMA;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test carevout heap type
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_HEAP_RESERVED;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test sram heap type
#ifdef HOBOT_J6P
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
#endif

	// test carevout 2 heap type
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test default heap type
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_MASK;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test dma heap type
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_HEAP_DMA;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test carevout heap type
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_HEAP_RESERVED;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test sram heap type
#ifdef HOBOT_J6P
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
#endif

	// test carevout 2 heap type
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test default heap type
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_MASK;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_alloc_com_buf_useless_pool_flag) {
	uint64_t size = 1024 * 64; // 64K
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_MEM_POOL;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test dma heap type
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_HEAP_DMA;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(com_buf.flags & HB_MEM_USAGE_MEM_POOL, 0);

	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);

	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test dma heap type
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_HEAP_DMA;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(com_buf.flags & HB_MEM_USAGE_MEM_POOL, 0);

	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);

	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_alloc_graph_buf_useless_pool_flag) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test dma heap type
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_pool_destroy(graph_buf.fd[0]), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);

	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test dma heap type
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_pool_destroy(graph_buf.fd[0]), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);

	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_pool_create_initialized_flag) {
	uint64_t i, j, size = 1024 * 640, read_size = size/100, final = 0; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_pool_t pool = {0, };
	uint8_t tmp = 55;

	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);

		// test initialized flag
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MAP_INITIALIZED;
		// here we should allocate more than one page size 4k, or the cma will initialize it to zero after free
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		for (j = 0; j < read_size; j++) {
			ASSERT_EQ(com_buf.virt_addr[j], '\0');
			com_buf.virt_addr[j] = tmp;
		}
		printf("%s start address %p.\n", TAG, com_buf.virt_addr);
		ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);

		// test uinitialized flag
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MAP_UNINITIALIZED;
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		final = 0;
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		for (j = 0; j < read_size; j++) {
			final += com_buf.virt_addr[j];
		}
		EXPECT_NE(final, '\0');
		printf("%s final 0x%lx start address %p.\n", TAG, final, com_buf.virt_addr);
		ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);

		// test initialized flag
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MAP_INITIALIZED;
		// here we should allocate more than one page size 4k, or the cma will initialize it to zero after free
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		for (j = 0; j < read_size; j++) {
			ASSERT_EQ(com_buf.virt_addr[j], '\0');
			com_buf.virt_addr[j] = tmp;
		}
		printf("%s start address %p.\n", TAG, com_buf.virt_addr);
		ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);

		// test uinitialized flag
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MAP_UNINITIALIZED;
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		final = 0;
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		for (j = 0; j < read_size; j++) {
			final += com_buf.virt_addr[j];
		}
		EXPECT_NE(final, '\0');
		printf("%s final 0x%lx start address %p.\n", TAG, final, com_buf.virt_addr);
		ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_pool_create_cache_flag) {
	uint64_t i, size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_pool_t pool = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);
		// test uncached mem, we should do this with some hardware ip
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN ; // uncached memory
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);

		// test cached mem, we should do this with some hardware ip
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED; // cached memory
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);
		// test uncached mem, we should do this with some hardware ip
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN ; // uncached memory
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);

		// test cached mem, we should do this with some hardware ip
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED; // cached memory
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_pool_create_read_write_flag) {
	uint64_t i, size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_pool_t pool = {0, };
	uint8_t tmp;

	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);
		// test read flag
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN;
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		tmp = 55;
		// we should enable below code if asan is off
		//com_buf.virt_addr[0] = tmp;
		//ASSERT_NE(com_buf.virt_addr[0], tmp);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);

		// test write, notice on arm platform PROT_WRITE implies PROT_READ.
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		// we should enable below code if asan is off
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		com_buf.virt_addr[0] = 5;
		printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		tmp = 55;
		com_buf.virt_addr[0] = tmp;
		ASSERT_EQ(com_buf.virt_addr[0], tmp);
		printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);

		// test read and write, notice on arm platform PROT_WRITE implies PROT_READ.
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		// we should enable below code if asan is off
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		com_buf.virt_addr[0] = 5;
		printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		tmp = 55;
		com_buf.virt_addr[0] = tmp;
		ASSERT_EQ(com_buf.virt_addr[0], tmp);
		printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);

		// test non
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_NEVER;
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		// we should enable below code if asan is off
		//com_buf.virt_addr[0] = 5;
		//printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		//tmp = 55;
		//com_buf.virt_addr[0] = tmp;
		//ASSERT_NE(com_buf.virt_addr[0], tmp);
		//printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);
		// test read flag
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN;
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		tmp = 55;
		// we should enable below code if asan is off
		//com_buf.virt_addr[0] = tmp;
		//ASSERT_NE(com_buf.virt_addr[0], tmp);
		printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);

		// test write, notice on arm platform PROT_WRITE implies PROT_READ.
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		// we should enable below code if asan is off
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		com_buf.virt_addr[0] = 5;
		printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		tmp = 55;
		com_buf.virt_addr[0] = tmp;
		ASSERT_EQ(com_buf.virt_addr[0], tmp);
		printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);

		// test read and write, notice on arm platform PROT_WRITE implies PROT_READ.
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		// we should enable below code if asan is off
		com_buf.virt_addr[0] = 5;
		printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		tmp = 55;
		com_buf.virt_addr[0] = tmp;
		ASSERT_EQ(com_buf.virt_addr[0], tmp);
		printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);

		// test non
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_NEVER;
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		// we should enable below code if asan is off
		//com_buf.virt_addr[0] = 5;
		//printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		//tmp = 55;
		//com_buf.virt_addr[0] = tmp;
		//ASSERT_NE(com_buf.virt_addr[0], tmp);
		//printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_pool_create_hw_flag) {
	uint64_t i, j;
	uint64_t size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_pool_t pool = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		for (j = 0; j < sizeof(avail_hw_flag)/sizeof(avail_hw_flag[0]); j++) {
			printf("%s [%d:%d] Test heap 0x%lx and hw flag 0x%lx.\n",
				TAG, getpid(), getppid(), avail_heap_flag[i], avail_hw_flag[j]);
			flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
				HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED |
				avail_hw_flag[j];
			ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
			ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
			ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);
		}
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		for (j = 0; j < sizeof(avail_hw_flag)/sizeof(avail_hw_flag[0]); j++) {
			printf("%s [%d:%d] Test heap 0x%lx and hw flag 0x%lx.\n",
				TAG, getpid(), getppid(), avail_heap_flag[i], avail_hw_flag[j]);
			flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
				HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED |
				avail_hw_flag[j];
			ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
			ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
			ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);
		}
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_pool_create_work_with_invalidate_flush_buf) {
	uint64_t size = 1024 * 1024 * 4; // 4M
	uint64_t offset = 0, offset_size;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset = 0;
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);


	// test uncached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset = 0;
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset = 0;
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);


	// test uncached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset = 0;
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_pool_create_work_with_invalidate_flush_buf_time) {
	uint64_t size = 1024 * 1024 * 40; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t offset = 0, offset_size;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	offset_size = size;
	startTime = get_time_us();
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	// test uncached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	offset_size = size;
	startTime = get_time_us();
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	endTime = get_time_us();
	deltaTime2 = endTime - startTime;
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	printf("%s Delta time1 %lu time2 %lu for size %lu.\n", TAG, deltaTime1, deltaTime2, size);
	EXPECT_GT(deltaTime1, deltaTime2 * 2);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	offset_size = size;
	startTime = get_time_us();
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	// test uncached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	offset_size = size;
	startTime = get_time_us();
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	endTime = get_time_us();
	deltaTime2 = endTime - startTime;
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	printf("%s Delta time1 %lu time2 %lu for size %lu.\n", TAG, deltaTime1, deltaTime2, size);
	EXPECT_GT(deltaTime1, deltaTime2 * 2);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_pool_create_work_with_get_free_buf) {
	uint64_t size = 1024 * 64; // 64K
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_MEM_POOL;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t com_buf2 = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)com_buf.virt_addr, &com_buf2), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)com_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_free_buf(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)com_buf.virt_addr, &com_buf2), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)com_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_free_buf(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_pool_create_work_with_get_buf_info) {
	uint64_t size = 1024 * 64; // 64K
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_MEM_POOL;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	int32_t valid;
	uint64_t paddr, start;

	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr, &paddr), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start, &size, &flags), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_free_buf(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, 1, &valid), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr, &paddr), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start, &size, &flags), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_free_buf(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_pool_create_work_with_import_buf) {
	uint64_t size = 1024 * 64; // 64K
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MEM_POOL;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, }, out_buf = { 0, };
	char * tmp_vaddr;
	char tmp_val = 0x5a;

	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	tmp_vaddr = (char *)com_buf.virt_addr;
	*tmp_vaddr = tmp_val;
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf), (int32_t)0);
	ASSERT_NE((uint64_t)out_buf.virt_addr, 0UL);
	if (out_buf.virt_addr == NULL) {
		return;
	}
	tmp_vaddr = (char *)out_buf.virt_addr;
	ASSERT_EQ(*tmp_vaddr, tmp_val);
	ASSERT_EQ(hb_mem_free_buf(pool.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	tmp_vaddr = (char *)com_buf.virt_addr;
	*tmp_vaddr = tmp_val;
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf), (int32_t)0);
	tmp_vaddr = (char *)out_buf.virt_addr;
	ASSERT_EQ(*tmp_vaddr, tmp_val);
	ASSERT_EQ(hb_mem_free_buf(pool.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_pool_destroy_invalid_parameter) {
	uint64_t size = 1024 * 1024 * 4; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t fd = 0;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };

	// test before open
	ASSERT_EQ(hb_mem_pool_destroy(-1), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_destroy(fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_pool_destroy(-1), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// test output informations
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);

	flags = HB_MEM_USAGE_CPU_READ_NEVER;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_pool_destroy(-1), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_destroy(fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_pool_destroy(-1), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// test output informations
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);

	flags = HB_MEM_USAGE_CPU_READ_NEVER;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_pool_destroy) {
	uint64_t size = 1024 * 1024 * 4; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_pool_t pool = {0, };
	hb_mem_pool_t pool2 = {0, };

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test output informations
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool2), (int32_t)0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool2.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test output informations
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool2), (int32_t)0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool2.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_pool_alloc_buf_invalid_parameter) {
	uint64_t size = 1024 * 1024 * 4, alloc_size; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t fd = 0;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };

	// test before open
	ASSERT_EQ(hb_mem_pool_alloc_buf(-1, size, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_alloc_buf(fd, 0, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_alloc_buf(fd, size, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_alloc_buf(fd, size, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_pool_alloc_buf(-1, size, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_alloc_buf(fd, 0, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_alloc_buf(fd, size, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// allocate memory pool
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test allocate and free pool buffer
	alloc_size = size/2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd + 1, alloc_size, &out_buf), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// allocate memory pool
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test reallocate and free pool buffer
	alloc_size = size/2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	alloc_size = size/3;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);

	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_POOL_BUSY);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_pool_alloc_buf(-1, size, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_alloc_buf(fd, 0, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_alloc_buf(fd, size, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_alloc_buf(fd, size, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_pool_alloc_buf(-1, size, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_alloc_buf(fd, 0, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_alloc_buf(fd, size, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// allocate memory pool
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test allocate and free pool buffer
	alloc_size = size/2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd + 1, alloc_size, &out_buf), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// allocate memory pool
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test reallocate and free pool buffer
	alloc_size = size/2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	alloc_size = size/3;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);

	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_POOL_BUSY);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_pool_alloc_buf) {
	uint64_t i, num, size = 1024 * 1024 * 4, alloc_size; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_pool_t pool = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	flags = HB_MEM_USAGE_CPU_READ_OFTEN |
		HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)pool.page_size, 0UL);
	if (pool.page_size == 0) {
		return;
	}
	num = size / pool.page_size;
	alloc_size = pool.page_size;
	for (i = 0; i < num; i++) {
		ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
		assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	}
	ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), (int32_t)HB_MEM_ERR_POOL_BUSY);

	flags = HB_MEM_USAGE_CPU_READ_OFTEN |
		HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)pool.page_size, 0UL);
	if (pool.page_size == 0) {
		return;
	}
	num = size / pool.page_size;
	alloc_size = pool.page_size;
	for (i = 0; i < num; i++) {
		ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
		assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	}
	ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), (int32_t)HB_MEM_ERR_POOL_BUSY);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	flags = HB_MEM_USAGE_CPU_READ_OFTEN |
		HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)pool.page_size, 0UL);
	if (pool.page_size == 0) {
		return;
	}
	num = size / pool.page_size;
	alloc_size = pool.page_size;
	for (i = 0; i < num; i++) {
		ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
		assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	}
	ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), (int32_t)HB_MEM_ERR_POOL_BUSY);

	flags = HB_MEM_USAGE_CPU_READ_OFTEN |
		HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)pool.page_size, 0UL);
	if (pool.page_size == 0) {
		return;
	}
	num = size / pool.page_size;
	alloc_size = pool.page_size;
	for (i = 0; i < num; i++) {
		ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
		assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	}
	ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), (int32_t)HB_MEM_ERR_POOL_BUSY);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_pool_alloc_buf_time) {
	uint64_t size = 1024 * 1024 * 4, alloc_size; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_pool_t pool = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2;

	ASSERT_EQ(hb_mem_module_open(), 0);

	flags = HB_MEM_USAGE_CPU_READ_OFTEN |
		HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	startTime = get_time_us();
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	startTime = get_time_us();
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, size, &out_buf), (int32_t)0);
	endTime = get_time_us();
	deltaTime2 = endTime - startTime;
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, size);

	printf("%s Delta time1 %lu time2 %lu for size %lu.\n", TAG, deltaTime1, deltaTime2, size);
	EXPECT_GT(deltaTime1, deltaTime2 * 2);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), (int32_t)0);

	alloc_size = 4 * 1024;
	startTime = get_time_us();
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, size, &out_buf), (int32_t)0);
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, size);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), (int32_t)0);

	ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), (int32_t)0);

	startTime = get_time_us();
	ASSERT_EQ(hb_mem_alloc_com_buf(alloc_size, flags, &out_buf), (int32_t)0);
	endTime = get_time_us();
	deltaTime2 = endTime - startTime;
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), (int32_t)0);

	printf("%s Delta time1 %lu time2 %lu for size %lu.\n", TAG, deltaTime1, deltaTime2, alloc_size);
	EXPECT_GT(deltaTime2, deltaTime1);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_pool_alloc_buf_work_with_invalidate_flush_buf) {
	uint64_t size = 1024 * 64, alloc_size; // 64K
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_MEM_POOL;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t out_buf2 = {0, };
	uint64_t offset_size;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	alloc_size = size / 2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_buf2), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf2, alloc_size);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)out_buf.virt_addr, &out_buf2), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf2, alloc_size);
	offset_size = alloc_size;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)out_buf.virt_addr, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)out_buf.virt_addr, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test uncached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	alloc_size = size / 2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_buf2), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf2, alloc_size);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)out_buf.virt_addr, &out_buf2), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf2, alloc_size);
	offset_size = alloc_size;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)out_buf.virt_addr, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)out_buf.virt_addr, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	alloc_size = size / 2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_buf2), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf2, alloc_size);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)out_buf.virt_addr, &out_buf2), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf2, alloc_size);
	offset_size = alloc_size;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)out_buf.virt_addr, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)out_buf.virt_addr, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test uncached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	alloc_size = size / 2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_buf2), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf2, alloc_size);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)out_buf.virt_addr, &out_buf2), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf2, alloc_size);
	offset_size = alloc_size;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)out_buf.virt_addr, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)out_buf.virt_addr, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_pool_alloc_buf_work_with_get_free_buf) {
	uint64_t size = 1024 * 64, alloc_size; // 4K
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_MEM_POOL;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t out_buf2 = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	alloc_size = size / 2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_buf2), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf2, alloc_size);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)out_buf.virt_addr, &out_buf2), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf2, alloc_size);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), (int32_t)HB_MEM_ERR_POOL_BUSY);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf.virt_addr), 0);

	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	alloc_size = size / 2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_buf2), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf2, alloc_size);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)out_buf.virt_addr, &out_buf2), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf2, alloc_size);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), (int32_t)HB_MEM_ERR_POOL_BUSY);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf.virt_addr), 0);

	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_pool_alloc_buf_work_with_get_buf_info) {
	uint64_t size = 1024 * 1024 * 4, alloc_size; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_MEM_POOL;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t out_buf2 = {0, };
	int32_t valid;
	uint64_t paddr, start;

	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	alloc_size = size / 2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)out_buf.virt_addr, 1, &valid), (int32_t)0);
	ASSERT_EQ(valid, 1);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)out_buf.virt_addr, &paddr), (int32_t)0);
	ASSERT_EQ(paddr, out_buf.phys_addr);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)out_buf.virt_addr, &start, &size, &flags), (int32_t)0);
	ASSERT_EQ(start, (uint64_t)out_buf.virt_addr);
	ASSERT_EQ(size, out_buf.size);
	ASSERT_EQ(flags, out_buf.flags);

	alloc_size = size / 3;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf2), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf2, alloc_size);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)out_buf2.virt_addr, 1, &valid), (int32_t)0);
	ASSERT_EQ(valid, 1);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)out_buf2.virt_addr, &paddr), (int32_t)0);
	ASSERT_EQ(paddr, out_buf2.phys_addr);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)out_buf2.virt_addr, &start, &size, &flags), (int32_t)0);
	ASSERT_EQ(start, (uint64_t)out_buf2.virt_addr);
	ASSERT_EQ(size, out_buf2.size);
	ASSERT_EQ(flags, out_buf2.flags);

	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf2.virt_addr), 0);

	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	alloc_size = size / 2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)out_buf.virt_addr, 1, &valid), (int32_t)0);
	ASSERT_EQ(valid, 1);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)out_buf.virt_addr, &paddr), (int32_t)0);
	ASSERT_EQ(paddr, out_buf.phys_addr);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)out_buf.virt_addr, &start, &size, &flags), (int32_t)0);
	ASSERT_EQ(start, (uint64_t)out_buf.virt_addr);
	ASSERT_EQ(size, out_buf.size);
	ASSERT_EQ(flags, out_buf.flags);

	alloc_size = size / 3;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf2), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf2, alloc_size);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)out_buf2.virt_addr, 1, &valid), (int32_t)0);
	ASSERT_EQ(valid, 1);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)out_buf2.virt_addr, &paddr), (int32_t)0);
	ASSERT_EQ(paddr, out_buf2.phys_addr);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)out_buf2.virt_addr, &start, &size, &flags), (int32_t)0);
	ASSERT_EQ(start, (uint64_t)out_buf2.virt_addr);
	ASSERT_EQ(size, out_buf2.size);
	ASSERT_EQ(flags, out_buf2.flags);

	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf2.virt_addr), 0);

	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_pool_alloc_buf_work_with_import_buf) {
	uint64_t size = 1024 * 1024 * 4, alloc_size; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t out_buf2 = {0, };
	hb_mem_common_buf_t import_buf = {0, };
	hb_mem_common_buf_t import_buf2 = {0, };
	char * tmp_vaddr;
	char tmp_val = 0x5a;

	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	alloc_size = size / 2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	ASSERT_NE((uint64_t)out_buf.virt_addr, 0UL);
	if (out_buf.virt_addr == NULL) {
		return;
	}
	tmp_vaddr = (char *)out_buf.virt_addr;
	*tmp_vaddr = tmp_val;
	ASSERT_EQ(hb_mem_import_com_buf(&out_buf, &import_buf), (int32_t)0);
	ASSERT_EQ(import_buf.phys_addr + import_buf.offset, (uint64_t)out_buf.phys_addr);
	ASSERT_EQ(import_buf.share_id, out_buf.share_id);
	ASSERT_EQ(import_buf.size, out_buf.size);
	ASSERT_EQ(import_buf.flags, out_buf.flags & (~HB_MEM_USAGE_MEM_POOL));
	ASSERT_EQ(import_buf.offset, out_buf.offset);
	tmp_vaddr = (char *)import_buf.virt_addr;
	ASSERT_EQ(*tmp_vaddr, tmp_val);

	alloc_size = size / 2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf2), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf2, alloc_size);
	ASSERT_NE((uint64_t)out_buf2.virt_addr, 0UL);
	if (out_buf2.virt_addr == NULL) {
		return;
	}
	tmp_vaddr = (char *)out_buf2.virt_addr;
	*tmp_vaddr = tmp_val;
	ASSERT_EQ(hb_mem_import_com_buf(&out_buf2, &import_buf2), (int32_t)0);
	ASSERT_EQ(import_buf2.phys_addr + import_buf2.offset, (uint64_t)out_buf2.phys_addr);
	ASSERT_EQ(import_buf2.share_id, out_buf2.share_id);
	ASSERT_EQ(import_buf2.size, out_buf2.size);
	ASSERT_EQ(import_buf2.flags, out_buf2.flags & (~HB_MEM_USAGE_MEM_POOL));
	ASSERT_EQ(import_buf2.offset, out_buf2.offset);
	ASSERT_NE((uint64_t)import_buf2.virt_addr, 0UL);
	if (import_buf2.virt_addr == NULL) {
		return;
	}
	tmp_vaddr = (char *)import_buf2.virt_addr;
	ASSERT_EQ(*tmp_vaddr, tmp_val);

	ASSERT_EQ(hb_mem_free_buf(import_buf2.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(import_buf.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf2.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	alloc_size = size / 2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	tmp_vaddr = (char *)out_buf.virt_addr;
	*tmp_vaddr = tmp_val;
	ASSERT_EQ(hb_mem_import_com_buf(&out_buf, &import_buf), (int32_t)0);
	ASSERT_EQ(import_buf.phys_addr + import_buf.offset, (uint64_t)out_buf.phys_addr);
	ASSERT_EQ(import_buf.share_id, out_buf.share_id);
	ASSERT_EQ(import_buf.size, out_buf.size);
	ASSERT_EQ(import_buf.flags, out_buf.flags & (~HB_MEM_USAGE_MEM_POOL));
	ASSERT_EQ(import_buf.offset, out_buf.offset);
	tmp_vaddr = (char *)import_buf.virt_addr;
	ASSERT_EQ(*tmp_vaddr, tmp_val);

	alloc_size = size / 2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf2), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf2, alloc_size);
	ASSERT_NE((uint64_t)out_buf2.virt_addr, 0UL);
	if (out_buf2.virt_addr == NULL) {
		return;
	}
	tmp_vaddr = (char *)out_buf2.virt_addr;
	*tmp_vaddr = tmp_val;
	ASSERT_EQ(hb_mem_import_com_buf(&out_buf2, &import_buf2), (int32_t)0);
	ASSERT_EQ(import_buf2.phys_addr + import_buf2.offset, (uint64_t)out_buf2.phys_addr);
	ASSERT_EQ(import_buf2.share_id, out_buf2.share_id);
	ASSERT_EQ(import_buf2.size, out_buf2.size);
	ASSERT_EQ(import_buf2.flags, out_buf2.flags & (~HB_MEM_USAGE_MEM_POOL));
	ASSERT_EQ(import_buf2.offset, out_buf2.offset);
	ASSERT_NE((uint64_t)import_buf2.virt_addr, 0UL);
	if (import_buf2.virt_addr == NULL) {
		return;
	}
	tmp_vaddr = (char *)import_buf2.virt_addr;
	ASSERT_EQ(*tmp_vaddr, tmp_val);

	ASSERT_EQ(hb_mem_free_buf(import_buf2.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(import_buf.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf2.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_pool_free_buf_invalid_parameter) {
	uint64_t size = 1024 * 1024 * 4, alloc_size; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t vaddr = 1;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t out_buf2 = {0, };

	// test before open
	ASSERT_EQ(hb_mem_pool_free_buf(0), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_free_buf(vaddr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_pool_free_buf(0), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// allocate memory pool
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test allocate and free pool buffer
	alloc_size = size/2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// allocate memory pool
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test reallocate and free pool buffer
	alloc_size = size/2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	alloc_size = size/3;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf2), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf2.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_pool_free_buf(0), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_free_buf(vaddr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_pool_free_buf(0), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// allocate memory pool
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test allocate and free pool buffer
	alloc_size = size/2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// allocate memory pool
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test reallocate and free pool buffer
	alloc_size = size/2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	alloc_size = size/3;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf2), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf2.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_pool_free_buf) {
	uint64_t size = 1024 * 1024 * 4, alloc_size; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t out_buf2 = {0, };
	hb_mem_common_buf_t out_buf3 = {0, };

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test output informations
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	alloc_size = size/4;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	alloc_size = size/4;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf2), (int32_t)0);
	alloc_size = size/4;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf3), (int32_t)0);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf2.virt_addr), 0);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf3.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf3), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test output informations
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	alloc_size = size/4;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	alloc_size = size/4;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf2), (int32_t)0);
	alloc_size = size/4;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf3), (int32_t)0);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf2.virt_addr), 0);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf3.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf3), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_pool_get_info_invalid_parameter) {
	uint64_t size = 1024 * 1024 * 4, alloc_size; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t fd = 0;
	hb_mem_pool_t pool = {0, };
	hb_mem_pool_t out_pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };

	// test before open
	ASSERT_EQ(hb_mem_pool_get_info(-1, &pool), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_get_info(fd, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_get_info(fd, &pool), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_pool_get_info(-1, &pool), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_get_info(fd, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_get_info(fd, &pool), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);

	// allocate memory pool
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test get pool buffer info
	ASSERT_EQ(hb_mem_pool_get_info(pool.fd, &out_pool), (int32_t)0);
	assert_mem_pool_get_info(&pool, &out_pool);
	alloc_size = size/2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	ASSERT_EQ(hb_mem_pool_get_info(pool.fd, &out_pool), (int32_t)0);
	assert_mem_pool_get_info(&pool, &out_pool);

	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_get_info(pool.fd, &out_pool), (int32_t)0);
	assert_mem_pool_get_info(&pool, &out_pool);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_pool_get_info(pool.fd, &out_pool), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_pool_get_info(-1, &pool), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_get_info(fd, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_get_info(fd, &pool), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_pool_get_info(-1, &pool), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_pool_get_info(fd, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// allocate memory pool
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test get pool buffer info
	ASSERT_EQ(hb_mem_pool_get_info(pool.fd, &out_pool), (int32_t)0);
	assert_mem_pool_get_info(&pool, &out_pool);
	alloc_size = size/2;
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
	assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
	ASSERT_EQ(hb_mem_pool_get_info(pool.fd, &out_pool), (int32_t)0);
	assert_mem_pool_get_info(&pool, &out_pool);

	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_get_info(pool.fd, &out_pool), (int32_t)0);
	assert_mem_pool_get_info(&pool, &out_pool);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_pool_get_info(pool.fd, &out_pool), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_pool_get_info) {
	uint64_t i, num, size = 1024 * 1024 * 4, alloc_size; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_pool_t pool = {0, };
	hb_mem_pool_t out_pool = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	flags = HB_MEM_USAGE_CPU_READ_OFTEN |
		HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)pool.page_size, 0UL);
	if (pool.page_size == 0) {
		return;
	}
	num = size / pool.page_size;
	alloc_size = pool.page_size;
	for (i = 0; i < num; i++) {
		ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
		assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
		ASSERT_EQ(hb_mem_pool_get_info(pool.fd, &out_pool), (int32_t)0);
		assert_mem_pool_get_info(&pool, &out_pool);
		ASSERT_EQ(out_pool.flags, com_buf.flags);
		ASSERT_EQ(out_pool.size, com_buf.size);
		ASSERT_EQ(out_pool.fd, com_buf.fd);
		ASSERT_EQ(out_pool.total_page_cnt, (int32_t)num);
		ASSERT_EQ(out_pool.avail_page_cnt, (int32_t)(num - i - 1));
		ASSERT_EQ(out_pool.page_size, pool.page_size);
		ASSERT_EQ(out_pool.cur_client_cnt, (int32_t)(i+1));
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	flags = HB_MEM_USAGE_CPU_READ_OFTEN |
		HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)pool.page_size, 0UL);
	if (pool.page_size == 0) {
		return;
	}
	num = size / pool.page_size;
	alloc_size = pool.page_size;
	for (i = 0; i < num; i++) {
		ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
		assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
		ASSERT_EQ(hb_mem_pool_get_info(pool.fd, &out_pool), (int32_t)0);
		assert_mem_pool_get_info(&pool, &out_pool);
		ASSERT_EQ(out_pool.flags, com_buf.flags);
		ASSERT_EQ(out_pool.size, com_buf.size);
		ASSERT_EQ(out_pool.fd, com_buf.fd);
		ASSERT_EQ(out_pool.total_page_cnt, (int32_t)num);
		ASSERT_EQ(out_pool.avail_page_cnt, (int32_t)(num - i - 1));
		ASSERT_EQ(out_pool.page_size, pool.page_size);
		ASSERT_EQ(out_pool.cur_client_cnt, (int32_t)(i+1));
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

/************************************************************************************
**********************************memory queue interface*****************************
*************************************************************************************/
TEST_F(MemApiTest, test_hb_mem_create_buf_queue) {
	//uint64_t size = 1024 * 4; // 4k
	//int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_buf_queue_t queue = {0, };
	hb_mem_buf_queue_t queue2 = {0, };
	hb_mem_buf_queue_t queue3 = {0, };
	hb_mem_buf_queue_t queue4 = {0, };
	#define QUEUE_BUF_CNT 1000
	hb_mem_buf_queue_t test_queue[QUEUE_BUF_CNT];

	memset(&queue, 0x00, sizeof(queue));
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		memset(&test_queue[i], 0x00, sizeof(test_queue[i]));
	}

	// test before open
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(com_buf);
	ASSERT_EQ(hb_mem_create_buf_queue(NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = 0;
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = 0;
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(com_buf);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)HB_MEM_ERR_QUEUE_ALREADY_EXIST);
	printf("%s Create buffer queue.\n", TAG);
	queue2.count = QUEUE_ITEM_CNT;
	queue2.item_size = sizeof(com_buf);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue2), (int32_t)0);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue2), (int32_t)HB_MEM_ERR_QUEUE_ALREADY_EXIST);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	printf("%s Try to create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Try to destroy unexist buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue2), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
	printf("%s Destroy buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	printf ("%s Create buffer queue list\n", TAG);
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		test_queue[i].count = 5;
		test_queue[i].item_size = sizeof(com_buf);
		ASSERT_EQ(hb_mem_create_buf_queue(&test_queue[i]), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_destroy_buf_queue(&test_queue[i]), (int32_t)0);
	}
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	queue3.count = QUEUE_ITEM_CNT;
	queue3.item_size = sizeof(com_buf);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue3), (int32_t)0);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue3), (int32_t)HB_MEM_ERR_QUEUE_ALREADY_EXIST);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue3), (int32_t)0);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue3), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test for graphic buffer
	// test before open
	memset(&queue, 0x00, sizeof(queue));
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		memset(&test_queue[i], 0x00, sizeof(test_queue[i]));
	}

	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(graph_buf);
	ASSERT_EQ(hb_mem_create_buf_queue(NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = 0;
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = 0;
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(graph_buf);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)HB_MEM_ERR_QUEUE_ALREADY_EXIST);
	printf("%s Create buffer queue.\n", TAG);
	memset(&queue2, 0x00, sizeof(queue2));
	queue2.count = QUEUE_ITEM_CNT;
	queue2.item_size = sizeof(graph_buf);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue2), (int32_t)0);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue2), (int32_t)HB_MEM_ERR_QUEUE_ALREADY_EXIST);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	printf("%s Try to create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Try to destroy unexist buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue2), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
	printf("%s Destroy buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	printf ("%s Create buffer queue list\n", TAG);
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		test_queue[i].count = 5;
		test_queue[i].item_size = sizeof(graph_buf);
		ASSERT_EQ(hb_mem_create_buf_queue(&test_queue[i]), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_destroy_buf_queue(&test_queue[i]), (int32_t)0);
	}
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	queue4.count = QUEUE_ITEM_CNT;
	queue4.item_size = sizeof(graph_buf);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue4), (int32_t)0);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue4), (int32_t)HB_MEM_ERR_QUEUE_ALREADY_EXIST);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue4), (int32_t)0);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue4), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_destroy_buf_queue) {
	//uint64_t size = 1024 * 4; // 4k
	//int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t unique_id;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_buf_queue_t queue;
	#define QUEUE_BUF_CNT 1000
	hb_mem_buf_queue_t test_queue[QUEUE_BUF_CNT];

	memset(&queue, 0x00, sizeof(queue));
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		memset(&test_queue[i], 0x00, sizeof(test_queue[i]));
	}

	// test before open
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(com_buf);
	ASSERT_EQ(hb_mem_destroy_buf_queue(NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = 0;
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = 0;
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(com_buf);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
	queue.count = QUEUE_ITEM_CNT - 1;
	printf("%s Destroy buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(com_buf) - 1;
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(com_buf);
	unique_id = queue.unique_id;
	queue.unique_id = 0;
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.unique_id = unique_id;
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	printf("%s Try to create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Try to destroy unexist buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	printf ("%s Create buffer queue list\n", TAG);
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		test_queue[i].count = QUEUE_ITEM_CNT;
		test_queue[i].item_size = sizeof(com_buf);
		ASSERT_EQ(hb_mem_create_buf_queue(&test_queue[i]), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_destroy_buf_queue(&test_queue[i]), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test for graph buffer
	// test before open
	memset(&queue, 0x00, sizeof(queue));
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		memset(&test_queue[i], 0x00, sizeof(test_queue[i]));
	}
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(graph_buf);
	ASSERT_EQ(hb_mem_destroy_buf_queue(NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = 0;
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = 0;
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(graph_buf);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
	queue.count = QUEUE_ITEM_CNT - 1;
	printf("%s Destroy buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(graph_buf) - 1;
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(graph_buf);
	unique_id = queue.unique_id;
	queue.unique_id = 0;
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.unique_id = unique_id;
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	printf("%s Try to create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Try to destroy unexist buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	printf ("%s Create buffer queue list\n", TAG);
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		test_queue[i].count = QUEUE_ITEM_CNT;
		test_queue[i].item_size = sizeof(graph_buf);
		ASSERT_EQ(hb_mem_create_buf_queue(&test_queue[i]), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_destroy_buf_queue(&test_queue[i]), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_dequeue_buf) {
	//uint64_t size = 1024 * 4; // 4k
	//int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t unique_id;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_buf_queue_t queue;
	int32_t slot = 0;
	int64_t timeout = 0;
	#define QUEUE_BUF_CNT 1000
	hb_mem_buf_queue_t test_queue[QUEUE_BUF_CNT];
	uint64_t startTime, endTime;

	memset(&queue, 0x00, sizeof(queue));
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		memset(&test_queue[i], 0x00, sizeof(test_queue[i]));
	}

	// test before open
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(com_buf);
	ASSERT_EQ(hb_mem_dequeue_buf(NULL, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = 0;
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = 0;
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(com_buf);
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, NULL, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, NULL, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	printf("%s 1. Abnormal dequeue buffer.\n", TAG);
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);

	queue.count = QUEUE_ITEM_CNT - 1;
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(com_buf) - 1;
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(com_buf);
	unique_id = queue.unique_id;
	queue.unique_id = unique_id - 1;
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	queue.unique_id = unique_id;
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_QUEUE_NO_AVAILABLE_SLOT);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	printf("%s 2. Abnormal dequeue buffer.\n", TAG);
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)0);
	}
	timeout = 6000; // 6s
	startTime = get_time_us();
	printf("%s start waiting %lu.\n", TAG, startTime);
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_TIMEOUT);
	endTime = get_time_us();
	printf("%s end waiting %lu, interval %lu.\n", TAG, endTime,
		endTime - startTime);
	ASSERT_GE((int64_t)(endTime - startTime)/1000, timeout);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);

	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// TODO multithread to produce HB_MEM_ERR_QUEUE_DESTROYED

	printf("%s 3. Create queue list.\n", TAG);
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	printf ("%s Create buffer queue list\n", TAG);
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		test_queue[i].count = QUEUE_ITEM_CNT;
		test_queue[i].item_size = sizeof(com_buf);
		ASSERT_EQ(hb_mem_create_buf_queue(&test_queue[i]), (int32_t)0);
	}
	timeout = 0;
	for (int i = 0; i < QUEUE_BUF_CNT - 1; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&test_queue[i], &slot, &out_buf, timeout), (int32_t)0);
	}
	timeout = 999;
	ASSERT_EQ(hb_mem_dequeue_buf(&test_queue[999], &slot, &out_buf, timeout), (int32_t)0);
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_destroy_buf_queue(&test_queue[i]), (int32_t)0);
	}
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_dequeue_buf_graph_buf) {
	//uint64_t size = 1024 * 4; // 4k
	//int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t unique_id;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t out_buf = {0, };
	hb_mem_buf_queue_t queue;
	int32_t slot = 0;
	int64_t timeout = 0;
	#define QUEUE_BUF_CNT 1000
	hb_mem_buf_queue_t test_queue[QUEUE_BUF_CNT];
	uint64_t startTime, endTime;

	memset(&queue, 0x00, sizeof(queue));
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		memset(&test_queue[i], 0x00, sizeof(test_queue[i]));
	}

	// test before open
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(graph_buf);
	ASSERT_EQ(hb_mem_dequeue_buf(NULL, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = 0;
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = 0;
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(graph_buf);
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, NULL, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, NULL, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	printf("%s 1. Abnormal dequeue buffer.\n", TAG);
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);

	queue.count = QUEUE_ITEM_CNT - 1;
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(graph_buf) - 1;
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(graph_buf);
	unique_id = queue.unique_id;
	queue.unique_id = unique_id - 1;
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	queue.unique_id = unique_id;
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_QUEUE_NO_AVAILABLE_SLOT);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	printf("%s 2. Abnormal dequeue buffer.\n", TAG);
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)0);
	}
	timeout = 6000; // 6s
	startTime = get_time_us();
	printf("%s start waiting %lu.\n", TAG, startTime);
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_TIMEOUT);
	endTime = get_time_us();
	printf("%s end waiting %lu, interval %lu.\n", TAG, endTime,
		endTime - startTime);
	ASSERT_GE((int64_t)(endTime - startTime)/1000, timeout);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);

	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// TODO multithread to produce HB_MEM_ERR_QUEUE_DESTROYED

	printf("%s 3. Create queue list.\n", TAG);
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	printf ("%s Create buffer queue list\n", TAG);
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		test_queue[i].count = QUEUE_ITEM_CNT;
		test_queue[i].item_size = sizeof(graph_buf);
		ASSERT_EQ(hb_mem_create_buf_queue(&test_queue[i]), (int32_t)0);
	}
	timeout = 0;
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&test_queue[i], &slot, &out_buf, timeout), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_destroy_buf_queue(&test_queue[i]), (int32_t)0);
	}
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_queue_buf) {
	//uint64_t size = 1024 * 4; // 4k
	//int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t unique_id;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_buf_queue_t queue;
	#define QUEUE_BUF_CNT 1000
	int32_t slot = 0;
	int64_t timeout = 0;
	hb_mem_buf_queue_t test_queue[QUEUE_BUF_CNT];
	int32_t slot_array[QUEUE_ITEM_CNT];
	int32_t test_slot[QUEUE_BUF_CNT] = { 0, };

	memset(&queue, 0x00, sizeof(queue));
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		memset(&test_queue[i], 0x00, sizeof(test_queue[i]));
	}

	// test before open
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(com_buf);
	ASSERT_EQ(hb_mem_queue_buf(NULL, slot, &in_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = 0;
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = 0;
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(com_buf);
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	slot = -1;
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	slot  = 0;
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	printf("%s 1. Abnormal queue buffer.\n", TAG);
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);

	queue.count = QUEUE_ITEM_CNT - 1;
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(com_buf) - 1;
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(com_buf);
	unique_id = queue.unique_id;
	queue.unique_id = unique_id - 1;
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	queue.unique_id = unique_id;
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_QUEUE_WRONG_SLOT);
	slot = QUEUE_ITEM_CNT;
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_QUEUE_WRONG_SLOT);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	printf("%s 2. Abnormal queue buffer.\n", TAG);
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_queue_buf(&queue, slot_array[i], &in_buf), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_queue_buf(&queue, slot_array[i], &in_buf), (int32_t)HB_MEM_ERR_QUEUE_WRONG_SLOT);
	}
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// TODO multithread to produce HB_MEM_ERR_QUEUE_DESTROYED

	printf("%s 3. Create queue list.\n", TAG);
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf ("%s Create buffer queue list\n", TAG);
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		test_queue[i].count = QUEUE_ITEM_CNT;
		test_queue[i].item_size = sizeof(com_buf);
		ASSERT_EQ(hb_mem_create_buf_queue(&test_queue[i]), (int32_t)0);
	}
	timeout = 0;
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&test_queue[i], &test_slot[i], &out_buf, timeout), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_queue_buf(&test_queue[i], test_slot[i], &in_buf), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_destroy_buf_queue(&test_queue[i]), (int32_t)0);
	}
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_queue_buf_graph_buf) {
	//uint64_t size = 1024 * 4; // 4k
	//int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t unique_id;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t in_buf = {0, };
	hb_mem_buf_queue_t queue;
	#define QUEUE_BUF_CNT 1000
	int32_t slot = 0;
	int64_t timeout = 0;
	hb_mem_buf_queue_t test_queue[QUEUE_BUF_CNT];
	int32_t slot_array[QUEUE_ITEM_CNT];
	int32_t test_slot[QUEUE_BUF_CNT] = { 0, };

	memset(&queue, 0x00, sizeof(queue));
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		memset(&test_queue[i], 0x00, sizeof(test_queue[i]));
	}

	// test before open
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(graph_buf);
	ASSERT_EQ(hb_mem_queue_buf(NULL, slot, &in_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = 0;
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = 0;
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(graph_buf);
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	slot = -1;
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	slot  = 0;
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	printf("%s 1. Abnormal queue buffer.\n", TAG);
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);

	queue.count = QUEUE_ITEM_CNT - 1;
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(graph_buf) - 1;
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(graph_buf);
	unique_id = queue.unique_id;
	queue.unique_id = unique_id - 1;
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	queue.unique_id = unique_id;
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_QUEUE_WRONG_SLOT);
	slot = QUEUE_ITEM_CNT;
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_QUEUE_WRONG_SLOT);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	printf("%s 2. Abnormal queue buffer.\n", TAG);
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_queue_buf(&queue, slot_array[i], &in_buf), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_queue_buf(&queue, slot_array[i], &in_buf), (int32_t)HB_MEM_ERR_QUEUE_WRONG_SLOT);
	}
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// TODO multithread to produce HB_MEM_ERR_QUEUE_DESTROYED

	printf("%s 3. Create queue list.\n", TAG);
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf ("%s Create buffer queue list\n", TAG);
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		test_queue[i].count = QUEUE_ITEM_CNT;
		test_queue[i].item_size = sizeof(graph_buf);
		ASSERT_EQ(hb_mem_create_buf_queue(&test_queue[i]), (int32_t)0);
	}
	timeout = 0;
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&test_queue[i], &test_slot[i], &out_buf, timeout), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_queue_buf(&test_queue[i], test_slot[i], &in_buf), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_destroy_buf_queue(&test_queue[i]), (int32_t)0);
	}
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_queue_buf(&queue, slot, &in_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_request_buf) {
	//uint64_t size = 1024 * 4; // 4k
	//int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t unique_id;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_buf_queue_t queue;
	int32_t slot = 0;
	int64_t timeout = 0;
	#define QUEUE_BUF_CNT 1000
	int32_t slot_array[QUEUE_ITEM_CNT];
	hb_mem_buf_queue_t test_queue[QUEUE_BUF_CNT];
	int32_t test_slot[QUEUE_BUF_CNT];
	uint64_t startTime, endTime;

	memset(&queue, 0x00, sizeof(queue));
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		memset(&test_queue[i], 0x00, sizeof(test_queue[i]));
	}

	// test before open
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(com_buf);
	ASSERT_EQ(hb_mem_request_buf(NULL, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = 0;
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = 0;
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(com_buf);
	ASSERT_EQ(hb_mem_request_buf(&queue, NULL, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, NULL, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	printf("%s 1. Abnormal request buffer.\n", TAG);
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);

	queue.count = QUEUE_ITEM_CNT - 1;
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(com_buf) - 1;
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(com_buf);
	unique_id = queue.unique_id;
	queue.unique_id = unique_id - 1;
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	queue.unique_id = unique_id;
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_queue_buf(&queue, slot_array[i], &in_buf), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count - 1; i++) {
		ASSERT_EQ(hb_mem_request_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
	}
	timeout = 999;
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot_array[queue.count - 1], &out_buf, timeout), (int32_t)0);
	timeout = 0;
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_QUEUE_NO_AVAILABLE_SLOT);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	printf("%s 2. Abnormal request buffer.\n", TAG);
	printf("%s Open module.\n", TAG);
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
	timeout = 6000; // 6s
	startTime = get_time_us();
	printf("%s start waiting %lu.\n", TAG, startTime);
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_TIMEOUT);
	endTime = get_time_us();
	printf("%s end waiting %lu, interval %lu.\n", TAG, endTime,
		endTime - startTime);
	ASSERT_GE((int64_t)(endTime - startTime)/1000, timeout);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// TODO multithread to produce HB_MEM_ERR_QUEUE_DESTROYED

	printf("%s 3. Create queue list.\n", TAG);
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf ("%s Create buffer queue list\n", TAG);
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		test_queue[i].count = QUEUE_ITEM_CNT;
		test_queue[i].item_size = sizeof(com_buf);
		ASSERT_EQ(hb_mem_create_buf_queue(&test_queue[i]), (int32_t)0);
	}
	timeout = 0;
	for (uint32_t i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&test_queue[i], &test_slot[i], &out_buf, timeout), (int32_t)0);
	}
	for (uint32_t i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_queue_buf(&test_queue[i], test_slot[i], &in_buf), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_request_buf(&test_queue[i], &test_slot[i], &out_buf, timeout), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_destroy_buf_queue(&test_queue[i]), (int32_t)0);
	}
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_request_buf_graph_buf) {
	//uint64_t size = 1024 * 4; // 4k
	//int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t unique_id;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t in_buf = {0, };
	hb_mem_buf_queue_t queue;
	int32_t slot = 0;
	int64_t timeout = 0;
	#define QUEUE_BUF_CNT 1000
	int32_t slot_array[QUEUE_ITEM_CNT];
	hb_mem_buf_queue_t test_queue[QUEUE_BUF_CNT];
	int32_t test_slot[QUEUE_BUF_CNT];
	uint64_t startTime, endTime;

	memset(&queue, 0x00, sizeof(queue));
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		memset(&test_queue[i], 0x00, sizeof(test_queue[i]));
	}

	// test before open
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(graph_buf);
	ASSERT_EQ(hb_mem_request_buf(NULL, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = 0;
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = 0;
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(graph_buf);
	ASSERT_EQ(hb_mem_request_buf(&queue, NULL, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, NULL, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	printf("%s 1. Abnormal request buffer.\n", TAG);
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);

	queue.count = QUEUE_ITEM_CNT - 1;
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(graph_buf) - 1;
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(graph_buf);
	unique_id = queue.unique_id;
	queue.unique_id = unique_id - 1;
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	queue.unique_id = unique_id;
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_queue_buf(&queue, slot_array[i], &in_buf), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_request_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_QUEUE_NO_AVAILABLE_SLOT);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	printf("%s 2. Abnormal request buffer.\n", TAG);
	printf("%s Open module.\n", TAG);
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
	timeout = 6000; // 6s
	startTime = get_time_us();
	printf("%s start waiting %lu.\n", TAG, startTime);
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_TIMEOUT);
	endTime = get_time_us();
	printf("%s end waiting %lu, interval %lu.\n", TAG, endTime,
		endTime - startTime);
	ASSERT_GE((int64_t)(endTime - startTime)/1000, timeout);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// TODO multithread to produce HB_MEM_ERR_QUEUE_DESTROYED

	printf("%s 3. Create queue list.\n", TAG);
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf ("%s Create buffer queue list\n", TAG);
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		test_queue[i].count = QUEUE_ITEM_CNT;
		test_queue[i].item_size = sizeof(graph_buf);
		ASSERT_EQ(hb_mem_create_buf_queue(&test_queue[i]), (int32_t)0);
	}
	timeout = 0;
	for (uint32_t i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&test_queue[i], &test_slot[i], &out_buf, timeout), (int32_t)0);
	}
	for (uint32_t i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_queue_buf(&test_queue[i], test_slot[i], &in_buf), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_request_buf(&test_queue[i], &test_slot[i], &out_buf, timeout), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_destroy_buf_queue(&test_queue[i]), (int32_t)0);
	}
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_request_buf(&queue, &slot, &out_buf, timeout), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_release_buf) {
	//uint64_t size = 1024 * 4; // 4k
	//int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t unique_id;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_buf_queue_t queue;
	#define QUEUE_BUF_CNT 1000
	int32_t slot = 0;
	int64_t timeout = 0;
	hb_mem_buf_queue_t test_queue[QUEUE_BUF_CNT];
	int32_t slot_array[QUEUE_ITEM_CNT];
	int32_t test_slot[QUEUE_BUF_CNT] = { 0, };
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		memset(&test_queue[i], 0x00, sizeof(test_queue[i]));
	}

	memset(&queue, 0x00, sizeof(queue));

	// test before open
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(com_buf);
	ASSERT_EQ(hb_mem_release_buf(NULL, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = 0;
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = 0;
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(com_buf);
	slot = -1;
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	slot  = 0;
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	printf("%s 1. Abnormal queue buffer.\n", TAG);
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);

	queue.count = QUEUE_ITEM_CNT - 1;
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(com_buf) - 1;
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(com_buf);
	unique_id = queue.unique_id;
	queue.unique_id = unique_id - 1;
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	queue.unique_id = unique_id;
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_QUEUE_WRONG_SLOT);
	slot = QUEUE_ITEM_CNT;
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_QUEUE_WRONG_SLOT);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	printf("%s 2. Abnormal queue buffer.\n", TAG);
	printf("%s Open module.\n", TAG);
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
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_release_buf(&queue, slot_array[i]), (int32_t)HB_MEM_ERR_QUEUE_WRONG_SLOT);
	}
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// TODO multithread to produce HB_MEM_ERR_QUEUE_DESTROYED

	printf ("%s 3. Create buffer queue list\n", TAG);
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		test_queue[i].count = QUEUE_ITEM_CNT;
		test_queue[i].item_size = sizeof(com_buf);
		ASSERT_EQ(hb_mem_create_buf_queue(&test_queue[i]), (int32_t)0);
	}
	timeout = 0;
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&test_queue[i], &test_slot[i], &out_buf, timeout), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_queue_buf(&test_queue[i], test_slot[i], &in_buf), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_request_buf(&test_queue[i], &test_slot[i], &out_buf, timeout), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_release_buf(&test_queue[i], test_slot[i]), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_destroy_buf_queue(&test_queue[i]), (int32_t)0);
	}
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_release_buf_graph_buf) {
	//uint64_t size = 1024 * 4; // 4k
	//int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t unique_id;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t in_buf = {0, };
	hb_mem_buf_queue_t queue;
	#define QUEUE_BUF_CNT 1000
	int32_t slot = 0;
	int64_t timeout = 0;
	hb_mem_buf_queue_t test_queue[QUEUE_BUF_CNT];
	int32_t slot_array[QUEUE_ITEM_CNT];
	int32_t test_slot[QUEUE_BUF_CNT] = { 0, };
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		memset(&test_queue[i], 0x00, sizeof(test_queue[i]));
	}

	memset(&queue, 0x00, sizeof(queue));

	// test before open
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(graph_buf);
	ASSERT_EQ(hb_mem_release_buf(NULL, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = 0;
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = 0;
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(graph_buf);
	slot = -1;
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	slot  = 0;
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	printf("%s 1. Abnormal queue buffer.\n", TAG);
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);

	queue.count = QUEUE_ITEM_CNT - 1;
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(graph_buf) - 1;
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(graph_buf);
	unique_id = queue.unique_id;
	queue.unique_id = unique_id - 1;
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	queue.unique_id = unique_id;
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_QUEUE_WRONG_SLOT);
	slot = QUEUE_ITEM_CNT;
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_QUEUE_WRONG_SLOT);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	printf("%s 2. Abnormal queue buffer.\n", TAG);
	printf("%s Open module.\n", TAG);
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
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_release_buf(&queue, slot_array[i]), (int32_t)HB_MEM_ERR_QUEUE_WRONG_SLOT);
	}
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// TODO multithread to produce HB_MEM_ERR_QUEUE_DESTROYED

	printf ("%s 3. Create buffer queue list\n", TAG);
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		test_queue[i].count = QUEUE_ITEM_CNT;
		test_queue[i].item_size = sizeof(graph_buf);
		ASSERT_EQ(hb_mem_create_buf_queue(&test_queue[i]), (int32_t)0);
	}
	timeout = 0;
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&test_queue[i], &test_slot[i], &out_buf, timeout), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_queue_buf(&test_queue[i], test_slot[i], &in_buf), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_request_buf(&test_queue[i], &test_slot[i], &out_buf, timeout), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_release_buf(&test_queue[i], test_slot[i]), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_destroy_buf_queue(&test_queue[i]), (int32_t)0);
	}
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_release_buf(&queue, slot), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_cancel_buf) {
	//uint64_t size = 1024 * 4; // 4k
	//int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t unique_id;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_buf_queue_t queue;
	#define QUEUE_BUF_CNT 1000
	int32_t slot = 0;
	int64_t timeout = 0;
	hb_mem_buf_queue_t test_queue[QUEUE_BUF_CNT];
	int32_t slot_array[QUEUE_ITEM_CNT];
	int32_t test_slot[QUEUE_BUF_CNT] = { 0, };

	memset(&queue, 0x00, sizeof(queue));
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		memset(&test_queue[i], 0x00, sizeof(test_queue[i]));
	}

	// test before open
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(com_buf);
	ASSERT_EQ(hb_mem_cancel_buf(NULL, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = 0;
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = 0;
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(com_buf);
	slot = -1;
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	slot  = 0;
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	printf("%s 1. Abnormal queue buffer.\n", TAG);
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);

	queue.count = QUEUE_ITEM_CNT - 1;
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(com_buf) - 1;
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(com_buf);
	unique_id = queue.unique_id;
	queue.unique_id = unique_id - 1;
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	queue.unique_id = unique_id;
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_QUEUE_WRONG_SLOT);
	slot = QUEUE_ITEM_CNT;
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_QUEUE_WRONG_SLOT);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	printf("%s 2. Abnormal queue buffer.\n", TAG);
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_cancel_buf(&queue, slot_array[i]), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_cancel_buf(&queue, slot_array[i]), (int32_t)HB_MEM_ERR_QUEUE_WRONG_SLOT);
	}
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
		ASSERT_EQ(hb_mem_cancel_buf(&queue, slot_array[i]), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_cancel_buf(&queue, slot_array[i]), (int32_t)HB_MEM_ERR_QUEUE_WRONG_SLOT);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_request_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_release_buf(&queue, slot_array[i]), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// TODO multithread to produce HB_MEM_ERR_QUEUE_DESTROYED

	printf ("%s 3. Create buffer queue list\n", TAG);
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		test_queue[i].count = QUEUE_ITEM_CNT;
		test_queue[i].item_size = sizeof(com_buf);
		ASSERT_EQ(hb_mem_create_buf_queue(&test_queue[i]), (int32_t)0);
	}
	timeout = 0;
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&test_queue[i], &test_slot[i], &out_buf, timeout), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_cancel_buf(&test_queue[i], test_slot[i]), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&test_queue[i], &test_slot[i], &out_buf, timeout), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_queue_buf(&test_queue[i], test_slot[i], &in_buf), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_request_buf(&test_queue[i], &test_slot[i], &out_buf, timeout), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_cancel_buf(&test_queue[i], test_slot[i]), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_request_buf(&test_queue[i], &test_slot[i], &out_buf, timeout), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_release_buf(&test_queue[i], test_slot[i]), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_destroy_buf_queue(&test_queue[i]), (int32_t)0);
	}
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_cancel_buf_graph_buf) {
	//uint64_t size = 1024 * 4; // 4k
	//int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t unique_id;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t in_buf = {0, };
	hb_mem_buf_queue_t queue;
	#define QUEUE_BUF_CNT 1000
	int32_t slot = 0;
	int64_t timeout = 0;
	hb_mem_buf_queue_t test_queue[QUEUE_BUF_CNT];
	int32_t slot_array[QUEUE_ITEM_CNT];
	int32_t test_slot[QUEUE_BUF_CNT] = { 0, };

	memset(&queue, 0x00, sizeof(queue));
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		memset(&test_queue[i], 0x00, sizeof(test_queue[i]));
	}

	// test before open
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(graph_buf);
	ASSERT_EQ(hb_mem_cancel_buf(NULL, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = 0;
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = 0;
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(graph_buf);
	slot = -1;
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	slot  = 0;
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	printf("%s 1. Abnormal queue buffer.\n", TAG);
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);

	queue.count = QUEUE_ITEM_CNT - 1;
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(graph_buf) - 1;
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	queue.item_size = sizeof(graph_buf);
	unique_id = queue.unique_id;
	queue.unique_id = unique_id - 1;
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	queue.unique_id = unique_id;
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_QUEUE_WRONG_SLOT);
	slot = QUEUE_ITEM_CNT;
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_QUEUE_WRONG_SLOT);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_QUEUE_NOT_FOUND);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	printf("%s 2. Abnormal queue buffer.\n", TAG);
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_cancel_buf(&queue, slot_array[i]), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_cancel_buf(&queue, slot_array[i]), (int32_t)HB_MEM_ERR_QUEUE_WRONG_SLOT);
	}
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
		ASSERT_EQ(hb_mem_cancel_buf(&queue, slot_array[i]), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_cancel_buf(&queue, slot_array[i]), (int32_t)HB_MEM_ERR_QUEUE_WRONG_SLOT);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_request_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_release_buf(&queue, slot_array[i]), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// TODO multithread to produce HB_MEM_ERR_QUEUE_DESTROYED

	printf ("%s 3. Create buffer queue list\n", TAG);
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		test_queue[i].count = QUEUE_ITEM_CNT;
		test_queue[i].item_size = sizeof(graph_buf);
		ASSERT_EQ(hb_mem_create_buf_queue(&test_queue[i]), (int32_t)0);
	}
	timeout = 0;
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&test_queue[i], &test_slot[i], &out_buf, timeout), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_cancel_buf(&test_queue[i], test_slot[i]), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&test_queue[i], &test_slot[i], &out_buf, timeout), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_queue_buf(&test_queue[i], test_slot[i], &in_buf), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_request_buf(&test_queue[i], &test_slot[i], &out_buf, timeout), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_cancel_buf(&test_queue[i], test_slot[i]), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_request_buf(&test_queue[i], &test_slot[i], &out_buf, timeout), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_release_buf(&test_queue[i], test_slot[i]), (int32_t)0);
	}
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		ASSERT_EQ(hb_mem_destroy_buf_queue(&test_queue[i]), (int32_t)0);
	}
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_cancel_buf(&queue, slot), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

/************************************************************************************
********************************memory share pool interface**************************
*************************************************************************************/
TEST_F(MemApiTest, test_hb_mem_share_pool_create_invalid_parameter) {
	uint64_t size = 1024 * 1024 * 4; // 4M
	uint32_t num = 10;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_share_pool_t pool = {0, };

	// test before open
	ASSERT_EQ(hb_mem_share_pool_create(0, size, flags, &pool), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_create(num, 0, flags, &pool), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_share_pool_create(0, size, flags, &pool), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_create(num, 0, flags, &pool), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_create(num, size * 500, flags, &pool), (int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);

	// test output informations
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test allocation failure
#ifdef HOBOT_J6P
	size = 1024 * 1024 * 4 - 1; // 4M
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
#endif

	flags = HB_MEM_USAGE_CPU_READ_NEVER;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_share_pool_create(0, size, flags, &pool), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_create(num, 0, flags, &pool), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_share_pool_create(0, size, flags, &pool), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_create(num, 0, flags, &pool), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_create(num, size * 500, flags, &pool), (int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);

	// test output informations
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test allocation failure
#ifdef HOBOT_J6P
	size = 1024 * 1024 * 4 - 1; // 4M
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
#endif

	flags = HB_MEM_USAGE_CPU_READ_NEVER;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_share_pool_create_heap_flag) {
	uint32_t num = 10;
	uint64_t size = 1024 * 4; // 4K
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_share_pool_t pool = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test dma heap type
	size = 1024 * 4; // 4k
	flags = HB_MEM_USAGE_PRIV_HEAP_DMA;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test carevout heap type
	size = 1024 * 4; // 4k
	flags = HB_MEM_USAGE_PRIV_HEAP_RESERVED;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test sram heap type
#ifdef HOBOT_J6P
	size = 1024 * 4; // 4k
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
#endif

	// test carevout 2 heap type
	size = 1024 * 4; // 4k
	flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test default heap type
	size = 1024 * 4; // 4k
	flags = HB_MEM_USAGE_PRIV_MASK;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test dma heap type
	size = 1024 * 4; // 4k
	flags = HB_MEM_USAGE_PRIV_HEAP_DMA;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test carevout heap type
	size = 1024 * 4; // 4k
	flags = HB_MEM_USAGE_PRIV_HEAP_RESERVED;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test sram heap type
#ifdef HOBOT_J6P
	size = 1024 * 4; // 4k
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
#endif

	// test carevout 2 heap type
	size = 1024 * 4; // 4k
	flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test default heap type
	size = 1024 * 4; // 4k
	flags = HB_MEM_USAGE_PRIV_MASK;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_alloc_com_buf_useless_share_pool_flag) {
	uint64_t size = 1024 * 4; // 4K
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_MEM_POOL;
	hb_mem_share_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test dma heap type
	size = 1024 * 4; // 4k
	flags = HB_MEM_USAGE_PRIV_HEAP_DMA;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(com_buf.flags & HB_MEM_USAGE_MEM_POOL, 0);

	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);

	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test dma heap type
	size = 1024 * 4; // 4k
	flags = HB_MEM_USAGE_PRIV_HEAP_DMA;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(com_buf.flags & HB_MEM_USAGE_MEM_POOL, 0);

	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);

	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_alloc_graph_buf_useless_share_pool_flag) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test dma heap type
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_share_pool_destroy(graph_buf.fd[0]), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);

	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test dma heap type
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_share_pool_destroy(graph_buf.fd[0]), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);

	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_share_pool_create_cache_flag) {
	uint64_t i, num = 10, size = 1024 * 4; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_share_pool_t pool = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);
		// test uncached mem, we should do this with some hardware ip
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN ; // uncached memory
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
		ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);

		// test cached mem, we should do this with some hardware ip
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED; // cached memory
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
		ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);
		// test uncached mem, we should do this with some hardware ip
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN ; // uncached memory
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
		ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);

		// test cached mem, we should do this with some hardware ip
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED; // cached memory
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
		ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_share_pool_create_read_write_flag) {
	uint64_t i, num = 10, size = 1024 * 4; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_share_pool_t pool = {0, };
	uint8_t tmp;

	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);
		// test read flag
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN;
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		tmp = 55;
		// we should enable below code if asan is off
		//com_buf.virt_addr[0] = tmp;
		//ASSERT_NE(com_buf.virt_addr[0], tmp);
		printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
		ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);

		// test write, notice on arm platform PROT_WRITE implies PROT_READ.
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
		// we should enable below code if asan is off
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		com_buf.virt_addr[0] = 5;
		printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		tmp = 55;
		com_buf.virt_addr[0] = tmp;
		ASSERT_EQ(com_buf.virt_addr[0], tmp);
		printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
		ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);

		// test read and write, notice on arm platform PROT_WRITE implies PROT_READ.
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
		// we should enable below code if asan is off
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		com_buf.virt_addr[0] = 5;
		printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		tmp = 55;
		com_buf.virt_addr[0] = tmp;
		ASSERT_EQ(com_buf.virt_addr[0], tmp);
		printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
		ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);

		// test non
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_NEVER;
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
		// we should enable below code if asan is off
		//com_buf.virt_addr[0] = 5;
		//printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		//tmp = 55;
		//com_buf.virt_addr[0] = tmp;
		//ASSERT_NE(com_buf.virt_addr[0], tmp);
		//printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
		ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);

	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);
		// test read flag
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN;
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		tmp = 55;
		// we should enable below code if asan is off
		//com_buf.virt_addr[0] = tmp;
		//ASSERT_NE(com_buf.virt_addr[0], tmp);
		printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
		ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);

		// test write, notice on arm platform PROT_WRITE implies PROT_READ.
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
		// we should enable below code if asan is off
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		com_buf.virt_addr[0] = 5;
		printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		tmp = 55;
		com_buf.virt_addr[0] = tmp;
		ASSERT_EQ(com_buf.virt_addr[0], tmp);
		printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
		ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);

		// test read and write, notice on arm platform PROT_WRITE implies PROT_READ.
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
		// we should enable below code if asan is off
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		com_buf.virt_addr[0] = 5;
		printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		tmp = 55;
		com_buf.virt_addr[0] = tmp;
		ASSERT_EQ(com_buf.virt_addr[0], tmp);
		printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
		ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);

		// test non
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_NEVER;
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
		// we should enable below code if asan is off
		//com_buf.virt_addr[0] = 5;
		//printf("%s Read value %d.\n", TAG, com_buf.virt_addr[0]);
		//tmp = 55;
		//com_buf.virt_addr[0] = tmp;
		//ASSERT_NE(com_buf.virt_addr[0], tmp);
		//printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
		ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);

	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_share_pool_create_hw_flag) {
	uint64_t i, j, num = 10;
	uint64_t size = 1024 * 4; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_share_pool_t pool = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		for (j = 0; j < sizeof(avail_hw_flag)/sizeof(avail_hw_flag[0]); j++) {
			printf("%s [%d:%d] Test heap 0x%lx and hw flag 0x%lx.\n",
				TAG, getpid(), getppid(), avail_heap_flag[i], avail_hw_flag[j]);
			flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
				HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED |
				avail_hw_flag[j];
			ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
			ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
			ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
			ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);
		}
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		for (j = 0; j < sizeof(avail_hw_flag)/sizeof(avail_hw_flag[0]); j++) {
			printf("%s [%d:%d] Test heap 0x%lx and hw flag 0x%lx.\n",
				TAG, getpid(), getppid(), avail_heap_flag[i], avail_hw_flag[j]);
			flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
				HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED |
				avail_hw_flag[j];
			ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
			ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
			ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
			ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);
		}
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_share_pool_create_work_with_invalidate_flush_buf) {
	uint32_t num = 10;
	uint64_t size = 1024 * 1024 * 4; // 4M
	uint64_t offset = 0, offset_size;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_share_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset = 0;
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);


	// test uncached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset = 0;
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset = 0;
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);


	// test uncached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	offset = 0;
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_share_pool_create_work_with_invalidate_flush_buf_time) {
	uint32_t num = 10;
	uint64_t size = 1024 * 1024 * 40; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t offset = 0, offset_size;
	hb_mem_share_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
	offset_size = size;
	startTime = get_time_us();
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);

	// test uncached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
	offset_size = size;
	startTime = get_time_us();
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	endTime = get_time_us();
	deltaTime2 = endTime - startTime;
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);

	printf("%s Delta time1 %lu time2 %lu for size %lu.\n", TAG, deltaTime1, deltaTime2, size);
	EXPECT_GT(deltaTime1, deltaTime2 * 2);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
	offset_size = size;
	startTime = get_time_us();
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);

	// test uncached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
	offset_size = size;
	startTime = get_time_us();
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	endTime = get_time_us();
	deltaTime2 = endTime - startTime;
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);

	printf("%s Delta time1 %lu time2 %lu for size %lu.\n", TAG, deltaTime1, deltaTime2, size);
	EXPECT_GT(deltaTime1, deltaTime2 * 2);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_share_pool_create_work_with_get_buf_info) {
	uint32_t num = 10;
	uint64_t size = 1024 * 4; // 4K
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_share_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	int32_t valid;
	uint64_t paddr, start;

	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, 1, &valid), (int32_t)0);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr, &paddr), (int32_t)0);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start, &size, &flags), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(pool.fd), HB_MEM_ERR_NOT_ALLOW);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	flags = HB_MEM_USAGE_CPU_READ_NEVER;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, 1, &valid), (int32_t)0);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr, &paddr), (int32_t)0);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start, &size, &flags), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(pool.fd), HB_MEM_ERR_NOT_ALLOW);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_share_pool_create_work_with_import_buf) {
	uint32_t num = 10;
	uint64_t size = 1024 * 4; // 4K
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_share_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, }, out_buf = { 0, };
	char * tmp_vaddr;
	char tmp_val = 0x5a;

	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);

	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	tmp_vaddr = (char *)com_buf.virt_addr;
	*tmp_vaddr = tmp_val;
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf), (int32_t)0);
	ASSERT_NE((uint64_t)out_buf.virt_addr, 0UL);
	if (out_buf.virt_addr == NULL) {
		return;
	}
	tmp_vaddr = (char *)out_buf.virt_addr;
	ASSERT_EQ(*tmp_vaddr, tmp_val);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), HB_MEM_ERR_POOL_BUSY);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);

	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	tmp_vaddr = (char *)com_buf.virt_addr;
	*tmp_vaddr = tmp_val;
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf), (int32_t)0);
	ASSERT_NE((uint64_t)out_buf.virt_addr, 0UL);
	if (out_buf.virt_addr == NULL) {
		return;
	}
	tmp_vaddr = (char *)out_buf.virt_addr;
	ASSERT_EQ(*tmp_vaddr, tmp_val);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), HB_MEM_ERR_POOL_BUSY);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_share_pool_destroy_invalid_parameter) {
	uint64_t size = 1024 * 1024 * 4; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t fd = 0, num = 10;
	hb_mem_share_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };

	// test before open
	ASSERT_EQ(hb_mem_share_pool_destroy(-1), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_destroy(fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(-1), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// test output informations
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);

	flags = HB_MEM_USAGE_CPU_READ_NEVER;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_share_pool_destroy(-1), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_destroy(fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(-1), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// test output informations
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);

	flags = HB_MEM_USAGE_CPU_READ_NEVER;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_share_pool_destroy) {
	uint32_t num = 10;
	uint64_t size = 1024 * 1024 * 4; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_share_pool_t pool = {0, };
	hb_mem_share_pool_t pool2 = {0, };

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_share_pool_destroy(-1), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// test output informations
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool2), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool2.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test output informations
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool2), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool2.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_share_pool_alloc_buf_invalid_parameter) {
	uint32_t num = 10;
	uint64_t size = 1024 * 1024 * 4; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t fd = 0;
	hb_mem_share_pool_t pool = {0, };
	hb_mem_common_buf_t out_buf = {0, };

	// test before open
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(-1, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(fd, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(fd, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(fd, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(-1, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(fd, &out_buf), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(fd, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// allocate memory pool
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test allocate and free pool buffer
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd + 1, &out_buf), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
	
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// allocate memory pool	
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	// test reallocate and free pool buffer
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);

	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_POOL_BUSY);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(-1, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(fd, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(fd, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(fd, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(-1, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(fd, &out_buf), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(fd, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// allocate memory pool
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test allocate and free pool buffer
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd + 1, &out_buf), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
	
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// allocate memory pool	
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	// test reallocate and free pool buffer
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);

	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_POOL_BUSY);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_share_pool_alloc_buf) {
	uint64_t i, num = 10, size = 1024 * 1024 * 4; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_share_pool_t pool = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	flags = HB_MEM_USAGE_CPU_READ_OFTEN |
		HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	
	for (i = 0; i < num; i++) {
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_POOL_BUSY);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	flags = HB_MEM_USAGE_CPU_READ_OFTEN |
		HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	
	for (i = 0; i < num; i++) {
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)HB_MEM_ERR_POOL_BUSY);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_share_pool_alloc_buf_time) {
	uint64_t size = 1024 * 1024 * 4, alloc_size; // 4M
	uint32_t num = 10;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_share_pool_t pool = {0, };
	uint64_t startTime, endTime, deltaTime1, deltaTime2;

	ASSERT_EQ(hb_mem_module_open(), 0);

	flags = HB_MEM_USAGE_CPU_READ_OFTEN |
		HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	startTime = get_time_us();
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	startTime = get_time_us();
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
	endTime = get_time_us();
	deltaTime2 = endTime - startTime;

	printf("%s Delta time1 %lu time2 %lu for size %lu.\n", TAG, deltaTime1, deltaTime2, size);
	EXPECT_GT(deltaTime1, deltaTime2 * 2);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), (int32_t)0);

	alloc_size = 4 * 1024;
	startTime = get_time_us();
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
	endTime = get_time_us();
	deltaTime1 = endTime - startTime;
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), (int32_t)0);

	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)0);

	startTime = get_time_us();
	ASSERT_EQ(hb_mem_alloc_com_buf(alloc_size, flags, &out_buf), (int32_t)0);
	endTime = get_time_us();
	deltaTime2 = endTime - startTime;
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), (int32_t)0);

	printf("%s Delta time1 %lu time2 %lu for size %lu.\n", TAG, deltaTime1, deltaTime2, alloc_size);
	EXPECT_GT(deltaTime2, deltaTime1);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_share_pool_alloc_buf_work_with_invalidate_flush_buf) {
	uint64_t size = 1024 * 4; // 4K
	uint32_t num = 10;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_MEM_POOL;
	hb_mem_share_pool_t pool = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t out_buf2 = {0, };
	uint64_t offset_size;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)out_buf.virt_addr, &out_buf2), (int32_t)0);
	
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)out_buf.virt_addr, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)out_buf.virt_addr, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)out_buf.virt_addr, &out_buf2), (int32_t)0);
	
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)out_buf.virt_addr, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)out_buf.virt_addr, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_shre_pool_alloc_buf_work_with_get_buf_info) {
	uint64_t size = 1024 * 1024 * 4; // 4M
	uint32_t num = 10;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_MEM_POOL;
	hb_mem_share_pool_t pool = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t out_buf2 = {0, };
	int32_t valid;
	uint64_t paddr, start;

	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags&(~HB_MEM_USAGE_MEM_POOL));
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
	
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)out_buf.virt_addr, 1, &valid), (int32_t)0);
	ASSERT_EQ(valid, 1);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)out_buf.virt_addr, &paddr), (int32_t)0);
	ASSERT_EQ(paddr, out_buf.phys_addr);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)out_buf.virt_addr, &start, &size, &flags), (int32_t)0);
	ASSERT_EQ(start, (uint64_t)out_buf.virt_addr);
	ASSERT_EQ(size, out_buf.size);
	ASSERT_EQ(flags, out_buf.flags);

	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf2), (int32_t)0);

	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)out_buf2.virt_addr, 1, &valid), (int32_t)0);
	ASSERT_EQ(valid, 1);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)out_buf2.virt_addr, &paddr), (int32_t)0);
	ASSERT_EQ(paddr, out_buf2.phys_addr);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)out_buf2.virt_addr, &start, &size, &flags), (int32_t)0);
	ASSERT_EQ(start, (uint64_t)out_buf2.virt_addr);
	ASSERT_EQ(size, out_buf2.size);
	ASSERT_EQ(flags, out_buf2.flags);

	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf.virt_addr), HB_MEM_ERR_NOT_ALLOW);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf2.virt_addr), HB_MEM_ERR_NOT_ALLOW);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf2.virt_addr), (int32_t)0);

	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);
	flags = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_MEM_POOL;

	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags&(~HB_MEM_USAGE_MEM_POOL));
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
	
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)out_buf.virt_addr, 1, &valid), (int32_t)0);
	ASSERT_EQ(valid, 1);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)out_buf.virt_addr, &paddr), (int32_t)0);
	ASSERT_EQ(paddr, out_buf.phys_addr);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)out_buf.virt_addr, &start, &size, &flags), (int32_t)0);
	ASSERT_EQ(start, (uint64_t)out_buf.virt_addr);
	ASSERT_EQ(size, out_buf.size);
	ASSERT_EQ(flags, out_buf.flags);

	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf2), (int32_t)0);

	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)out_buf2.virt_addr, 1, &valid), (int32_t)0);
	ASSERT_EQ(valid, 1);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)out_buf2.virt_addr, &paddr), (int32_t)0);
	ASSERT_EQ(paddr, out_buf2.phys_addr);
	ASSERT_EQ(hb_mem_get_buf_info((uint64_t)out_buf2.virt_addr, &start, &size, &flags), (int32_t)0);
	ASSERT_EQ(start, (uint64_t)out_buf2.virt_addr);
	ASSERT_EQ(size, out_buf2.size);
	ASSERT_EQ(flags, out_buf2.flags);

	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf.virt_addr), HB_MEM_ERR_NOT_ALLOW);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf2.virt_addr), HB_MEM_ERR_NOT_ALLOW);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf2.virt_addr), (int32_t)0);

	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_share_pool_alloc_buf_work_with_import_buf) {
	uint64_t size = 1024 * 1024 * 4; // 4M
	uint32_t num = 10;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_share_pool_t pool = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t out_buf2 = {0, };
	hb_mem_common_buf_t import_buf = {0, };
	hb_mem_common_buf_t import_buf2 = {0, };
	char * tmp_vaddr;
	char tmp_val = 0x5a;

	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags&(~HB_MEM_USAGE_MEM_POOL));
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
	ASSERT_NE((uint64_t)out_buf.virt_addr, 0UL);
	if (out_buf.virt_addr == NULL) {
		return;
	}
	tmp_vaddr = (char *)out_buf.virt_addr;
	*tmp_vaddr = tmp_val;
	ASSERT_EQ(hb_mem_import_com_buf(&out_buf, &import_buf), (int32_t)0);
	ASSERT_EQ(import_buf.phys_addr + import_buf.offset, (uint64_t)out_buf.phys_addr);
	ASSERT_EQ(import_buf.share_id, out_buf.share_id);
	ASSERT_EQ(import_buf.size, out_buf.size);
	ASSERT_EQ(import_buf.flags, out_buf.flags & (~HB_MEM_USAGE_MEM_SHARE_POOL));
	ASSERT_EQ(import_buf.offset, out_buf.offset);
	tmp_vaddr = (char *)import_buf.virt_addr;
	ASSERT_EQ(*tmp_vaddr, tmp_val);

	// alloc_size = size / 2;
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf2), (int32_t)0);
	tmp_vaddr = (char *)out_buf.virt_addr;
	*tmp_vaddr = tmp_val;
	ASSERT_EQ(hb_mem_import_com_buf(&out_buf2, &import_buf2), (int32_t)0);
	ASSERT_EQ(import_buf2.phys_addr + import_buf2.offset, (uint64_t)out_buf2.phys_addr);
	ASSERT_EQ(import_buf2.share_id, out_buf2.share_id);
	ASSERT_EQ(import_buf2.size, out_buf2.size);
	ASSERT_EQ(import_buf2.flags, out_buf2.flags & (~HB_MEM_USAGE_MEM_SHARE_POOL));
	ASSERT_EQ(import_buf2.offset, out_buf2.offset);
	tmp_vaddr = (char *)import_buf.virt_addr;
	ASSERT_EQ(*tmp_vaddr, tmp_val);

	ASSERT_EQ(hb_mem_free_buf(import_buf2.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(import_buf.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf2.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags&(~HB_MEM_USAGE_MEM_POOL));
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
	ASSERT_NE((uint64_t)out_buf.virt_addr, 0UL);
	if (out_buf.virt_addr == NULL) {
		return;
	}
	tmp_vaddr = (char *)out_buf.virt_addr;
	*tmp_vaddr = tmp_val;
	ASSERT_EQ(hb_mem_import_com_buf(&out_buf, &import_buf), (int32_t)0);
	ASSERT_EQ(import_buf.phys_addr + import_buf.offset, (uint64_t)out_buf.phys_addr);
	ASSERT_EQ(import_buf.share_id, out_buf.share_id);
	ASSERT_EQ(import_buf.size, out_buf.size);
	ASSERT_EQ(import_buf.flags, out_buf.flags & (~HB_MEM_USAGE_MEM_SHARE_POOL));
	ASSERT_EQ(import_buf.offset, out_buf.offset);
	tmp_vaddr = (char *)import_buf.virt_addr;
	ASSERT_EQ(*tmp_vaddr, tmp_val);

	// alloc_size = size / 2;
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf2), (int32_t)0);
	ASSERT_NE((uint64_t)out_buf2.virt_addr, 0UL);
	if (out_buf2.virt_addr == NULL) {
		return;
	}
	tmp_vaddr = (char *)out_buf2.virt_addr;
	*tmp_vaddr = tmp_val;
	ASSERT_EQ(hb_mem_import_com_buf(&out_buf2, &import_buf2), (int32_t)0);
	ASSERT_EQ(import_buf2.phys_addr + import_buf2.offset, (uint64_t)out_buf2.phys_addr);
	ASSERT_EQ(import_buf2.share_id, out_buf2.share_id);
	ASSERT_EQ(import_buf2.size, out_buf2.size);
	ASSERT_EQ(import_buf2.flags, out_buf2.flags & (~HB_MEM_USAGE_MEM_SHARE_POOL));
	ASSERT_EQ(import_buf2.offset, out_buf2.offset);
	ASSERT_NE((uint64_t)import_buf2.virt_addr, 0UL);
	if (import_buf2.virt_addr == NULL) {
		return;
	}
	tmp_vaddr = (char *)import_buf2.virt_addr;
	ASSERT_EQ(*tmp_vaddr, tmp_val);

	ASSERT_EQ(hb_mem_free_buf(import_buf2.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(import_buf.fd), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf2.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_share_pool_free_buf_invalid_parameter) {
	uint64_t size = 1024 * 1024 * 4; // 4M
	uint32_t num = 10;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t vaddr = 1;
	hb_mem_share_pool_t pool = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t out_buf2 = {0, };

	// test before open
	ASSERT_EQ(hb_mem_share_pool_free_buf(0), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_free_buf(vaddr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_share_pool_free_buf(0), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// allocate memory pool
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags&(~HB_MEM_USAGE_MEM_POOL));
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test allocate and free pool buffer
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// allocate memory pool
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags&(~HB_MEM_USAGE_MEM_POOL));
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test reallocate and free pool buffer
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf2), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf2.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_share_pool_free_buf(0), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_share_pool_free_buf(vaddr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_share_pool_free_buf(0), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// allocate memory pool
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags&(~HB_MEM_USAGE_MEM_POOL));
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test allocate and free pool buffer
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// allocate memory pool
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	assert_mem_share_pool_info(&pool, num, size, flags&(~HB_MEM_USAGE_MEM_POOL));
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test reallocate and free pool buffer
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf2), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf2.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_share_pool_free_buf) {
	uint64_t size = 1024 * 1024 * 4; // 4M
	uint32_t num = 10;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_share_pool_t pool = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t out_buf2 = {0, };
	hb_mem_common_buf_t out_buf3 = {0, };

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test output informations
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
	
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf2), (int32_t)0);
	
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf3), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf2.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf3.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf3), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test output informations
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
	
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf2), (int32_t)0);
	
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf3), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf2.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf3.virt_addr), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf3), (int32_t)HB_MEM_ERR_POOL_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_share_pool_get_info) {
	uint64_t i, size = 1024 * 1024 * 4; // 4M
	uint32_t num = 10;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_share_pool_t pool = {0, };
	hb_mem_share_pool_t out_pool = {0, };

	ASSERT_EQ(hb_mem_share_pool_get_info(0, &out_pool), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_share_pool_get_info(-1, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	ASSERT_EQ(hb_mem_share_pool_get_info(0, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	for (i = 0; i < num; i++) {
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), (int32_t)0);
		// assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
		ASSERT_EQ(hb_mem_share_pool_get_info(pool.fd, &out_pool), (int32_t)0);
		// assert_mem_pool_get_info(&pool, &out_pool);
		ASSERT_EQ(out_pool.flags, com_buf.flags);
		ASSERT_EQ(out_pool.size, com_buf.size);
		ASSERT_EQ(out_pool.total_buf_cnt, (int32_t)num);
		ASSERT_EQ(out_pool.avail_buf_cnt, (int32_t)(num - i - 1));
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	for (i = 0; i < num; i++) {
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), (int32_t)0);
		// assert_mem_pool_buf_com_info(&com_buf, &out_buf, alloc_size);
		ASSERT_EQ(hb_mem_share_pool_get_info(pool.fd, &out_pool), (int32_t)0);
		// assert_mem_pool_get_info(&pool, &out_pool);
		ASSERT_EQ(out_pool.flags, com_buf.flags);
		ASSERT_EQ(out_pool.size, com_buf.size);
		ASSERT_EQ(out_pool.total_buf_cnt, (int32_t)num);
		ASSERT_EQ(out_pool.avail_buf_cnt, (int32_t)(num - i - 1));
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_alloc_com_buf_heap_flag2) {
	uint64_t size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t com_buf2 = {0, };
	hb_mem_common_buf_t info = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test dma heap type
	size = 1024 * 64; // 64k
	flags = HB_MEM_USAGE_PRIV_HEAP_DMA | HB_MEM_USAGE_HW_GDC;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(do_check_hw_memory_sys_commond(flags & HB_MEM_USAGE_PRIV_MASK, com_buf.flags & HB_MEM_USAGE_HW_MASK), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf2), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf2.fd, &info), 0);
	compare_get_common_buf(&com_buf2, &info);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf2.fd), 0);
	ASSERT_NE(do_check_hw_memory_sys_commond(flags & HB_MEM_USAGE_PRIV_MASK, com_buf.flags & HB_MEM_USAGE_HW_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

/**********************************************************************************************************************
***********************************************************************************************************************
***********************************************************************************************************************/
//graphic buffer group test
TEST_F(MemApiTest, test_hb_mem_alloc_graph_buf_group_invalid_parameter) {
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_common_buf_t com_info = {0, };
	hb_mem_graphic_buf_group_t graph_buf_group = {0, };
	hb_mem_graphic_buf_group_t info = {0, };
	int32_t planes, i;
	size_t luma_size, chroma_size, total_size;
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	// test before open
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(NULL, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, NULL, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, NULL, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, NULL, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, NULL, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, NULL, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, NULL, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, 0),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);


	// open module
	ASSERT_EQ(hb_mem_module_open(), 0);

	w[0] = -1;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	w[0] = 1920;
	h[0] = -1;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	h[0] = 1080;
	format[0] = MEM_PIX_FMT_NONE;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	format[0] = MEM_PIX_FMT_TOTAL;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	format[0] = MEM_PIX_FMT_NV12;
	stride[0] = w[0] - 1;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	stride[0] = -1;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	stride[0] = 0;
	vstride[0] = h[0] - 1;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	vstride[0] = -1;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	vstride[0] = 0;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, NULL, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// test output informations
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			w[i] = 1280;
			h[i] = 720;
			format[i] = MEM_PIX_FMT_NV12;
			flags[i] = HB_MEM_USAGE_CPU_READ_NEVER;
			stride[i] = 0;
			vstride[i] = 0;
		}
	}
	bitmap = 0;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, NULL, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	bitmap = 0xFF;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf_group.graph_group[0].fd[0], &info), 0);

	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			printf("count %d\n", i);
			ASSERT_EQ(get_ycbcr_info(w[i], h[i], format[i], stride[i], vstride[i], &planes,
				&luma_size, &chroma_size, &total_size), 0);
			ASSERT_EQ(graph_buf_group.graph_group[i].plane_cnt, planes);
			ASSERT_EQ(graph_buf_group.graph_group[i].format, format[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].width, w[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].height, h[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].stride, stride[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].vstride, vstride[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].stride, stride[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].flags, flags[i]);
			for (int j = 0; j < graph_buf_group.graph_group[i].plane_cnt; j++) {
				ASSERT_GE(graph_buf_group.graph_group[i].fd[j], 0);
				ASSERT_GT(graph_buf_group.graph_group[i].share_id[j], 0);
				ASSERT_EQ(graph_buf_group.graph_group[i].size[j], (j == 0) ? luma_size : chroma_size);
				ASSERT_GT(graph_buf_group.graph_group[i].virt_addr[j], (uint8_t *)0);
				ASSERT_GT(graph_buf_group.graph_group[i].phys_addr[j], 0ULL);
			}
			printf("%s Get luma size %lu, chroma size %lu.\n", TAG, luma_size, chroma_size);
			for (int j = 0; j < graph_buf_group.graph_group[i].plane_cnt; j++) {
				ASSERT_EQ(hb_mem_get_graph_buf(graph_buf_group.graph_group[i].fd[j], &graph_buf), 0);
				compare_get_graphic_buf(&graph_buf_group.graph_group[i], &graph_buf, graph_buf_group.graph_group[i].plane_cnt);
				ASSERT_EQ(hb_mem_get_com_buf(graph_buf_group.graph_group[i].fd[0], &com_info), (int32_t)HB_MEM_ERR_INVALID_FD);
				ASSERT_EQ(do_sys_command(flags[i] & HB_MEM_USAGE_PRIV_MASK), 0);
			}
		}
	}
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf_group.graph_group[0].fd[0], &info), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
	ASSERT_NE(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);

	// test allocation failure
#ifdef HOBOT_J6P
	w = 1920;
	h = 1080;
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
#endif

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(NULL, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, NULL, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, NULL, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, NULL, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, NULL, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, NULL, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, NULL, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, 0),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	// open module
	ASSERT_EQ(hb_mem_module_open(), 0);

	w[0] = -1;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	w[0] = 1920;
	h[0] = -1;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	h[0] = 1080;
	format[0] = MEM_PIX_FMT_NONE;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	format[0] = MEM_PIX_FMT_TOTAL;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	format[0] = MEM_PIX_FMT_NV12;
	stride[0] = w[0] - 1;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	stride[0] = -1;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	stride[0] = 0;
	vstride[0] = h[0] - 1;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	vstride[0] = -1;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	vstride[0] = 0;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, NULL, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// test output informations
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			w[i] = 1280;
			h[i] = 720;
			format[i] = MEM_PIX_FMT_NV12;
			flags[i] = HB_MEM_USAGE_CPU_READ_NEVER;
			stride[i] = 0;
			vstride[i] = 0;
		}
	}
	bitmap = 0;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, NULL, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	bitmap = 0xFF;
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)0);
	//ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);

	printf("alloc graphic buffer group done!\n");

	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			ASSERT_EQ(get_ycbcr_info(w[i], h[i], format[i], stride[i], vstride[i], &planes,
				&luma_size, &chroma_size, &total_size), 0);
			ASSERT_EQ(graph_buf_group.graph_group[i].plane_cnt, planes);
			ASSERT_EQ(graph_buf_group.graph_group[i].format, format[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].width, w[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].height, h[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].stride, stride[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].vstride, vstride[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].stride, stride[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].flags, flags[i]);
			for (int j = 0; j < graph_buf_group.graph_group[i].plane_cnt; j++) {
				ASSERT_GE(graph_buf_group.graph_group[i].fd[j], 0);
				ASSERT_GT(graph_buf_group.graph_group[i].share_id[j], 0);
				ASSERT_EQ(graph_buf_group.graph_group[i].size[j], (j == 0) ? luma_size : chroma_size);
				ASSERT_GT(graph_buf_group.graph_group[i].virt_addr[j], (uint8_t *)0);
				ASSERT_GT(graph_buf_group.graph_group[i].phys_addr[j], 0ULL);
			}
			printf("%s Get luma size %lu, chroma size %lu.\n", TAG, luma_size, chroma_size);
			for (int j = 0; j < graph_buf_group.graph_group[i].plane_cnt; j++) {
				ASSERT_EQ(hb_mem_get_graph_buf(graph_buf_group.graph_group[i].fd[j], &graph_buf), 0);
				compare_get_graphic_buf(&graph_buf_group.graph_group[i], &graph_buf, graph_buf_group.graph_group[i].plane_cnt);
				ASSERT_EQ(hb_mem_get_com_buf(graph_buf_group.graph_group[i].fd[0], &com_info), (int32_t)HB_MEM_ERR_INVALID_FD);
				ASSERT_EQ(do_sys_command(flags[i] & HB_MEM_USAGE_PRIV_MASK), 0);
			}
		}
	}
	printf("data check done!\n");
	ASSERT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
	ASSERT_NE(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);

	// test allocation failure
#ifdef HOBOT_J6P
	w = 1920;
	h = 1080;
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
#endif

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_alloc_graph_buf_group_heap_flag) {
	hb_mem_graphic_buf_group_t graph_buf = {0, };
	hb_mem_graphic_buf_group_t graph_buf2 = {0, };
	hb_mem_graphic_buf_group_t info = {0, };
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t i;

	// open module
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test DMA heap type
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			w[i] = 1280;
			h[i] = 720;
			format[i] = MEM_PIX_FMT_NV12;
			flags[i] = HB_MEM_USAGE_PRIV_HEAP_DMA;
			stride[i] = 0;
			vstride[i] = 0;
		}
	}
	printf("%s Allocate from dma.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf2, bitmap),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf2.graph_group[0].fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf2.graph_group[0].fd[0]), 0);

	// test Carveout heap type
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			flags[i] = HB_MEM_USAGE_PRIV_HEAP_RESERVED;
		}
	}
	printf("%s Allocate from reserved.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);

	// test heap type
#ifdef HOBOT_J6P
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			flags[i] = HB_MEM_USAGE_PRIV_HEAP_SRAM;
		}
	}
	printf("%s Allocate from sram.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
#endif

	// test heap type
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			flags[i] = HB_MEM_USAGE_PRIV_MASK;
		}
	}
	printf("%s Allocate from none.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);


	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);
	// test DMA heap type
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			w[i] = 1280;
			h[i] = 720;
			format[i] = MEM_PIX_FMT_NV12;
			flags[i] = HB_MEM_USAGE_PRIV_HEAP_DMA;
			stride[i] = 0;
			vstride[i] = 0;
		}
	}
	printf("%s Allocate from dma.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf2, bitmap),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf2.graph_group[0].fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf2.graph_group[0].fd[0]), 0);

	// test Carveout heap type
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			flags[i] = HB_MEM_USAGE_PRIV_HEAP_RESERVED;
		}
	}
	printf("%s Allocate from reserved.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);

	// test heap type
#ifdef HOBOT_J6P
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			flags[i] = HB_MEM_USAGE_PRIV_HEAP_SRAM;
		}
	}
	printf("%s Allocate from sram.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
#endif

	// test heap type
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			flags[i] = HB_MEM_USAGE_PRIV_MASK;
		}
	}
	printf("%s Allocate from none.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_alloc_graph_buf_group_initialized_flag) {
	hb_mem_graphic_buf_group_t graph_buf = {0, };
	hb_mem_graphic_buf_group_t info = {0, };
	uint64_t final = 0, i;
	int32_t j, k, check_size = 40, m;
	uint8_t tmp = 55;
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	// open module
	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);

		// test initialized flag
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				w[m] = 1280;
				h[m] = 720;
				format[m] = MEM_PIX_FMT_NV12;
				flags[m] = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MAP_INITIALIZED;
				stride[m] = 0;
				vstride[m] = 0;
			}
		}
		printf("%s Allocate with initialized flag.\n", TAG);
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1U << m)) {
				for (j = 0; j < graph_buf.graph_group[m].plane_cnt; j++) {
					for (k = 0; k < check_size; k++) {
						ASSERT_EQ(graph_buf.graph_group[m].virt_addr[j][k], '\0');
						graph_buf.graph_group[m].virt_addr[j][k] = tmp;
					}
				}
			}
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);

		// test uinitialized flag
		for (j = 0; j < HB_MEM_MAXIMUM_GRAPH_BUF; j++) {
			if (bitmap & (1u << j)) {
				flags[j] = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MAP_UNINITIALIZED;
			}
		}
		printf("%s Allocate with uninitialized flag.\n", TAG);
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1U << m)) {
				for (j = 0; j < graph_buf.graph_group[m].plane_cnt; j++) {
					final = 0;
					for (k = 0; k < check_size; k++) {
						final += graph_buf.graph_group[m].virt_addr[j][k];
					}
					EXPECT_NE(final, '\0');
					printf("%s final 0x%lx(j=%d, k=%d).\n", TAG, final, j, k);
				}
			}
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);

		// test initialized flag
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				w[m] = 1280;
				h[m] = 720;
				format[m] = MEM_PIX_FMT_NV12;
				flags[m] = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MAP_INITIALIZED;
				stride[m] = 0;
				vstride[m] = 0;
			}
		}
		printf("%s Allocate with initialized flag.\n", TAG);
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1U << m)) {
				for (j = 0; j < graph_buf.graph_group[m].plane_cnt; j++) {
					for (k = 0; k < check_size; k++) {
						ASSERT_EQ(graph_buf.graph_group[m].virt_addr[j][k], '\0');
						graph_buf.graph_group[m].virt_addr[j][k] = tmp;
					}
				}
			}
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);

		// test uinitialized flag
		for (j = 0; j < HB_MEM_MAXIMUM_GRAPH_BUF; j++) {
			if (bitmap & (1u << j)) {
				flags[j] = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MAP_UNINITIALIZED;
			}
		}
		printf("%s Allocate with uninitialized flag.\n", TAG);
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1U << m)) {
				for (j = 0; j < graph_buf.graph_group[m].plane_cnt; j++) {
					final = 0;
					for (k = 0; k < check_size; k++) {
						final += graph_buf.graph_group[m].virt_addr[j][k];
					}
					EXPECT_NE(final, '\0');
					printf("%s final 0x%lx(j=%d, k=%d).\n", TAG, final, j, k);
				}
			}
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_alloc_graph_buf_group_cache_flag) {
	hb_mem_graphic_buf_group_t graph_buf = {0, };
	hb_mem_graphic_buf_group_t info = {0, };
	uint64_t i;
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t m;

	// open module
	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);

		// test cached, we should do this with some hardware ip
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				w[m] = 1280;
				h[m] = 720;
				format[m] = MEM_PIX_FMT_NV12;
				flags[m] = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
				stride[m] = 0;
				vstride[m] = 0;
			}
		}
		printf("%s Allocate with cached flag.\n", TAG);
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);

		// test uncached, we should do this with some hardware ip
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				flags[m] = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_CPU_WRITE_OFTEN;
			}
		}
		printf("%s Allocate with uncached flag.\n", TAG);
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);

		// test cached, we should do this with some hardware ip
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				w[m] = 1280;
				h[m] = 720;
				format[m] = MEM_PIX_FMT_NV12;
				flags[m] = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
				stride[m] = 0;
				vstride[m] = 0;
			}
		}
		printf("%s Allocate with cached flag.\n", TAG);
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);

		// test uncached, we should do this with some hardware ip
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				flags[m] = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_CPU_WRITE_OFTEN;
			}
		}
		printf("%s Allocate with uncached flag.\n", TAG);
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_alloc_graph_buf_group_read_write_flag) {
	hb_mem_graphic_buf_group_t graph_buf = {0, };
	hb_mem_graphic_buf_group_t info = {0, };
	uint64_t i;
	int32_t j, m;
	uint8_t tmp = 55;
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%ld] Test heap 0x%lx.\n",
			TAG, getpid(), gettid(), avail_heap_flag[i]);
		// test read flag
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				w[m] = 1280;
				h[m] = 720;
				format[m] = MEM_PIX_FMT_NV12;
				flags[m] = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN;
				stride[m] = 0;
				vstride[m] = 0;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				for (j = 0; j < graph_buf.graph_group[m].plane_cnt; j++) {
					//printf("%s Read value %d.\n", TAG, graph_buf.graph_group[m].virt_addr[j][0]);
					// we should enable below code if asan is off
					//graph_buf.graph_group[m].virt_addr[j][0] = tmp;
					//ASSERT_NE(graph_buf.graph_group[m].virt_addr[j][0], tmp);
					//printf("%s Read value %d after write.\n", TAG, graph_buf.graph_group[m].virt_addr[j][0]);
				}
			}
		}
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);

		// test write, notice on arm platform PROT_WRITE implies PROT_READ.
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				flags[m] = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				for (j = 0; j < graph_buf.graph_group[m].plane_cnt; j++) {
					// we should enable below code if asan is off
					graph_buf.graph_group[m].virt_addr[j][0] = 5;
					printf("%s Read value[%d] %d.\n", TAG, j, graph_buf.graph_group[m].virt_addr[j][0]);
					tmp = 55;
					graph_buf.graph_group[m].virt_addr[j][0] = tmp;
					ASSERT_EQ(graph_buf.graph_group[m].virt_addr[j][0], tmp);
					printf("%s Read value[%d] %d after write.\n", TAG, j, graph_buf.graph_group[m].virt_addr[j][0]);
				}
			}
		}
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);

		// test read and write, notice on arm platform PROT_WRITE implies PROT_READ.
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				flags[m] = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				for (j = 0; j < graph_buf.graph_group[m].plane_cnt; j++) {
					// we should enable below code if asan is off
					graph_buf.graph_group[m].virt_addr[j][0] = 5;
					printf("%s Read value[%d] %d.\n", TAG, j, graph_buf.graph_group[m].virt_addr[j][0]);
					tmp = 55;
					graph_buf.graph_group[m].virt_addr[j][0] = tmp;
					ASSERT_EQ(graph_buf.graph_group[m].virt_addr[j][0], tmp);
					printf("%s Read value[%d] %d after write.\n", TAG, j, graph_buf.graph_group[m].virt_addr[j][0]);
				}
			}
		}
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);

		// test non
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				flags[m] = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_NEVER;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				for (j = 0; j < graph_buf.graph_group[m].plane_cnt; j++) {
					// we should enable below code if asan is off
					/*graph_buf.graph_group[m].virt_addr[j][0] = 5;
					printf("%s Read value %d.\n", TAG, graph_buf.graph_group[m].virt_addr[j][0]);
					tmp = 55;
					graph_buf.graph_group[m].virt_addr[j][0] = tmp;
					ASSERT_NE(graph_buf.graph_group[m].virt_addr[j][0], tmp);
					printf("%s Read value %d after write.\n", TAG, graph_buf.graph_group[m].virt_addr[j][0]);*/
				}
			}
		}
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);

	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%ld] Test heap 0x%lx.\n",
			TAG, getpid(), gettid(), avail_heap_flag[i]);
		// test read flag
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				w[m] = 1280;
				h[m] = 720;
				format[m] = MEM_PIX_FMT_NV12;
				flags[m] = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN;
				stride[m] = 0;
				vstride[m] = 0;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				for (j = 0; j < graph_buf.graph_group[m].plane_cnt; j++) {
					//printf("%s Read value %d.\n", TAG, graph_buf.graph_group[m].virt_addr[j][0]);
					// we should enable below code if asan is off
					//graph_buf.graph_group[m].virt_addr[j][0] = tmp;
					//ASSERT_NE(graph_buf.graph_group[m].virt_addr[j][0], tmp);
					//printf("%s Read value %d after write.\n", TAG, graph_buf.graph_group[m].virt_addr[j][0]);
				}
			}
		}
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);

		// test write, notice on arm platform PROT_WRITE implies PROT_READ.
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				flags[m] = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				for (j = 0; j < graph_buf.graph_group[m].plane_cnt; j++) {
					// we should enable below code if asan is off
					graph_buf.graph_group[m].virt_addr[j][0] = 5;
					printf("%s Read value[%d] %d.\n", TAG, j, graph_buf.graph_group[m].virt_addr[j][0]);
					tmp = 55;
					graph_buf.graph_group[m].virt_addr[j][0] = tmp;
					ASSERT_EQ(graph_buf.graph_group[m].virt_addr[j][0], tmp);
					printf("%s Read value[%d] %d after write.\n", TAG, j, graph_buf.graph_group[m].virt_addr[j][0]);
				}
			}
		}
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);

		// test read and write, notice on arm platform PROT_WRITE implies PROT_READ.
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				flags[m] = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				for (j = 0; j < graph_buf.graph_group[m].plane_cnt; j++) {
					// we should enable below code if asan is off
					graph_buf.graph_group[m].virt_addr[j][0] = 5;
					printf("%s Read value[%d] %d.\n", TAG, j, graph_buf.graph_group[m].virt_addr[j][0]);
					tmp = 55;
					graph_buf.graph_group[m].virt_addr[j][0] = tmp;
					ASSERT_EQ(graph_buf.graph_group[m].virt_addr[j][0], tmp);
					printf("%s Read value[%d] %d after write.\n", TAG, j, graph_buf.graph_group[m].virt_addr[j][0]);
				}
			}
		}
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);

		// test non
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				flags[m] = avail_heap_flag[i] | HB_MEM_USAGE_CPU_WRITE_NEVER;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				for (j = 0; j < graph_buf.graph_group[m].plane_cnt; j++) {
					// we should enable below code if asan is off
					/*graph_buf.graph_group[m].virt_addr[j][0] = 5;
					printf("%s Read value %d.\n", TAG, graph_buf.graph_group[m].virt_addr[j][0]);
					tmp = 55;
					graph_buf.graph_group[m].virt_addr[j][0] = tmp;
					ASSERT_NE(graph_buf.graph_group[m].virt_addr[j][0], tmp);
					printf("%s Read value %d after write.\n", TAG, graph_buf.graph_group[m].virt_addr[j][0]);*/
				}
			}
		}
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);

	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_alloc_graph_buf_group_hw_flag) {
	uint64_t i, j;
	int32_t m;
	hb_mem_graphic_buf_group_t graph_buf = {0, };
	hb_mem_graphic_buf_group_t info = {0, };
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			w[m] = 1280;
			h[m] = 720;
			format[m] = MEM_PIX_FMT_NV12;
			stride[m] = 0;
			vstride[m] = 0;
		}
	}
	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		for (j = 0; j < sizeof(avail_hw_flag)/sizeof(avail_hw_flag[0]); j++) {
			printf("%s [%d:%ld] Test heap 0x%lx and hw flag 0x%lx.\n",
				TAG, getpid(), gettid(), avail_heap_flag[i], avail_hw_flag[j]);
			for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
				if (bitmap & (1u << m)) {
					flags[m] = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
						HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED |
						avail_hw_flag[j];
				}
			}
			ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
				(int32_t)0);
			ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
			ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
			ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
		}
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			w[m] = 1280;
			h[m] = 720;
			format[m] = MEM_PIX_FMT_NV12;
			stride[m] = 0;
			vstride[m] = 0;
		}
	}
	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		for (j = 0; j < sizeof(avail_hw_flag)/sizeof(avail_hw_flag[0]); j++) {
			printf("%s [%d:%ld] Test heap 0x%lx and hw flag 0x%lx.\n",
				TAG, getpid(), gettid(), avail_heap_flag[i], avail_hw_flag[j]);
			for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
				if (bitmap & (1u << m)) {
					flags[m] = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
						HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED |
						avail_hw_flag[j];
				}
			}
			ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
				(int32_t)0);
			ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
			ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
			ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
		}
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_alloc_graph_group_com_buf_format) {
	int32_t input_format;
	hb_mem_graphic_buf_group_t graph_buf = {0, };
	hb_mem_graphic_buf_group_t info = {0, };
	int32_t planes, m;
	size_t luma_size, chroma_size, total_size, size;
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test yuv format
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			w[m] = 1280;
			h[m] = 720;
			format[m] = (int32_t)MEM_PIX_FMT_NONE;
			flags[m] = HB_MEM_USAGE_PRIV_HEAP_DMA;
			stride[m] = 0;
			vstride[m] = 0;
		}
	}
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			format[m] = (int32_t)MEM_PIX_FMT_TOTAL;
		}
	}
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);

	for (input_format = MEM_PIX_FMT_YUV420P; input_format <= MEM_PIX_FMT_YUV400; input_format++) {
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				format[m] = input_format;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				ASSERT_EQ(get_ycbcr_info(w[m], h[m], format[m], stride[m], vstride[m], &planes,
					&luma_size, &chroma_size, &total_size), 0);
				ASSERT_EQ(graph_buf.graph_group[m].plane_cnt, planes);
				ASSERT_EQ(graph_buf.graph_group[m].format, input_format);
				ASSERT_EQ(graph_buf.graph_group[m].width, w[m]);
				ASSERT_EQ(graph_buf.graph_group[m].height, h[m]);
				ASSERT_EQ(graph_buf.graph_group[m].stride, stride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].vstride, vstride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].stride, stride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].flags, flags[m]);
				for (int j = 0; j < graph_buf.graph_group[m].plane_cnt; j++) {
					ASSERT_GE(graph_buf.graph_group[m].fd[j], 0);
					ASSERT_GT(graph_buf.graph_group[m].share_id[j], 0);
					ASSERT_EQ(graph_buf.graph_group[m].size[j], (j == 0) ? luma_size : chroma_size);
					ASSERT_GT(graph_buf.graph_group[m].virt_addr[j], (uint8_t *)0);
					ASSERT_GT(graph_buf.graph_group[m].phys_addr[j], 0ULL);
				}
				ASSERT_EQ(do_sys_command(flags[m] & HB_MEM_USAGE_PRIV_MASK), 0);
				printf("%s Get planes %d luma size %lu, chroma size %lu for format %d.\n",
					TAG, planes, luma_size, chroma_size, input_format);
			}
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
	}

	// test rgb format
	for (input_format = MEM_PIX_FMT_RGB565; input_format <= MEM_PIX_FMT_BGRA; input_format++) {
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				format[m] = input_format;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);

		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				ASSERT_EQ(get_rgb_info(w[m], h[m], format[m], stride[m], vstride[m], &planes, &size), 0);
				ASSERT_EQ(graph_buf.graph_group[m].plane_cnt, planes);
				ASSERT_EQ(graph_buf.graph_group[m].format, input_format);
				ASSERT_EQ(graph_buf.graph_group[m].width, w[m]);
				ASSERT_EQ(graph_buf.graph_group[m].height, h[m]);
				ASSERT_EQ(graph_buf.graph_group[m].stride, stride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].vstride, vstride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].stride, stride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].flags, flags[m]);
				for (int j = 0; j < graph_buf.graph_group[m].plane_cnt; j++) {
					ASSERT_GE(graph_buf.graph_group[m].fd[j], 0);
					ASSERT_GT(graph_buf.graph_group[m].share_id[j], 0);
					ASSERT_EQ(graph_buf.graph_group[m].size[j], size);
					ASSERT_GT(graph_buf.graph_group[m].virt_addr[j], (uint8_t *)0);
					ASSERT_GT(graph_buf.graph_group[m].phys_addr[j], 0ULL);
				}
				ASSERT_EQ(do_sys_command(flags[m] & HB_MEM_USAGE_PRIV_MASK), 0);
				printf("%s Get planes %d size %lu for format %d.\n",
					TAG, planes, size, input_format);
			}
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
	}

	for (input_format = MEM_PIX_FMT_RAW8; input_format <= MEM_PIX_FMT_RAW24; input_format++) {
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				format[m] = input_format;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);

		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				ASSERT_EQ(get_raw_info(w[m], h[m], format[m], stride[m], vstride[m], &planes, &size), 0);
				ASSERT_EQ(graph_buf.graph_group[m].plane_cnt, planes);
				ASSERT_EQ(graph_buf.graph_group[m].format, input_format);
				ASSERT_EQ(graph_buf.graph_group[m].width, w[m]);
				ASSERT_EQ(graph_buf.graph_group[m].height, h[m]);
				ASSERT_EQ(graph_buf.graph_group[m].stride, stride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].vstride, vstride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].stride, stride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].flags, flags[m]);
				for (int j = 0; j < graph_buf.graph_group[m].plane_cnt; j++) {
					ASSERT_GE(graph_buf.graph_group[m].fd[j], 0);
					ASSERT_GT(graph_buf.graph_group[m].share_id[j], 0);
					ASSERT_EQ(graph_buf.graph_group[m].size[j], size);
					ASSERT_GT(graph_buf.graph_group[m].virt_addr[j], (uint8_t *)0);
					ASSERT_GT(graph_buf.graph_group[m].phys_addr[j], 0ULL);
				}
				ASSERT_EQ(do_sys_command(flags[m] & HB_MEM_USAGE_PRIV_MASK), 0);
				printf("%s Get planes %d size %lu for format %d.\n",
					TAG, planes, size, input_format);
			}
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test yuv format
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			w[m] = 1280;
			h[m] = 720;
			format[m] = (int32_t)MEM_PIX_FMT_NONE;
			flags[m] = HB_MEM_USAGE_PRIV_HEAP_DMA;
			stride[m] = 0;
			vstride[m] = 0;
		}
	}
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			format[m] = (int32_t)MEM_PIX_FMT_TOTAL;
		}
	}
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)HB_MEM_ERR_INVALID_PARAMS);

	for (input_format = MEM_PIX_FMT_YUV420P; input_format <= MEM_PIX_FMT_YUV400; input_format++) {
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				format[m] = input_format;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				ASSERT_EQ(get_ycbcr_info(w[m], h[m], format[m], stride[m], vstride[m], &planes,
					&luma_size, &chroma_size, &total_size), 0);
				ASSERT_EQ(graph_buf.graph_group[m].plane_cnt, planes);
				ASSERT_EQ(graph_buf.graph_group[m].format, input_format);
				ASSERT_EQ(graph_buf.graph_group[m].width, w[m]);
				ASSERT_EQ(graph_buf.graph_group[m].height, h[m]);
				ASSERT_EQ(graph_buf.graph_group[m].stride, stride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].vstride, vstride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].stride, stride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].flags, flags[m]);
				for (int j = 0; j < graph_buf.graph_group[m].plane_cnt; j++) {
					ASSERT_GE(graph_buf.graph_group[m].fd[j], 0);
					ASSERT_GT(graph_buf.graph_group[m].share_id[j], 0);
					ASSERT_EQ(graph_buf.graph_group[m].size[j], (j == 0) ? luma_size : chroma_size);
					ASSERT_GT(graph_buf.graph_group[m].virt_addr[j], (uint8_t *)0);
					ASSERT_GT(graph_buf.graph_group[m].phys_addr[j], 0ULL);
				}
				ASSERT_EQ(do_sys_command(flags[m] & HB_MEM_USAGE_PRIV_MASK), 0);
				printf("%s Get planes %d luma size %lu, chroma size %lu for format %d.\n",
					TAG, planes, luma_size, chroma_size, input_format);
			}
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
	}

	// test rgb format
	for (input_format = MEM_PIX_FMT_RGB565; input_format <= MEM_PIX_FMT_BGRA; input_format++) {
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				format[m] = input_format;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);

		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				ASSERT_EQ(get_rgb_info(w[m], h[m], format[m], stride[m], vstride[m], &planes, &size), 0);
				ASSERT_EQ(graph_buf.graph_group[m].plane_cnt, planes);
				ASSERT_EQ(graph_buf.graph_group[m].format, input_format);
				ASSERT_EQ(graph_buf.graph_group[m].width, w[m]);
				ASSERT_EQ(graph_buf.graph_group[m].height, h[m]);
				ASSERT_EQ(graph_buf.graph_group[m].stride, stride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].vstride, vstride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].stride, stride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].flags, flags[m]);
				for (int j = 0; j < graph_buf.graph_group[m].plane_cnt; j++) {
					ASSERT_GE(graph_buf.graph_group[m].fd[j], 0);
					ASSERT_GT(graph_buf.graph_group[m].share_id[j], 0);
					ASSERT_EQ(graph_buf.graph_group[m].size[j], size);
					ASSERT_GT(graph_buf.graph_group[m].virt_addr[j], (uint8_t *)0);
					ASSERT_GT(graph_buf.graph_group[m].phys_addr[j], 0ULL);
				}
				ASSERT_EQ(do_sys_command(flags[m] & HB_MEM_USAGE_PRIV_MASK), 0);
				printf("%s Get planes %d size %lu for format %d.\n",
					TAG, planes, size, input_format);
			}
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
	}

	for (input_format = MEM_PIX_FMT_RAW8; input_format <= MEM_PIX_FMT_RAW24; input_format++) {
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				format[m] = input_format;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);

		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				ASSERT_EQ(get_raw_info(w[m], h[m], format[m], stride[m], vstride[m], &planes, &size), 0);
				ASSERT_EQ(graph_buf.graph_group[m].plane_cnt, planes);
				ASSERT_EQ(graph_buf.graph_group[m].format, input_format);
				ASSERT_EQ(graph_buf.graph_group[m].width, w[m]);
				ASSERT_EQ(graph_buf.graph_group[m].height, h[m]);
				ASSERT_EQ(graph_buf.graph_group[m].stride, stride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].vstride, vstride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].stride, stride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].flags, flags[m]);
				for (int j = 0; j < graph_buf.graph_group[m].plane_cnt; j++) {
					ASSERT_GE(graph_buf.graph_group[m].fd[j], 0);
					ASSERT_GT(graph_buf.graph_group[m].share_id[j], 0);
					ASSERT_EQ(graph_buf.graph_group[m].size[j], size);
					ASSERT_GT(graph_buf.graph_group[m].virt_addr[j], (uint8_t *)0);
					ASSERT_GT(graph_buf.graph_group[m].phys_addr[j], 0ULL);
				}
				ASSERT_EQ(do_sys_command(flags[m] & HB_MEM_USAGE_PRIV_MASK), 0);
				printf("%s Get planes %d size %lu for format %d.\n",
					TAG, planes, size, input_format);
			}
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_alloc_graph_group_com_buf_contiguous_flag) {
	hb_mem_graphic_buf_group_t graph_buf = {0, };
	hb_mem_graphic_buf_group_t info = {0, };
	int32_t planes, i, m, input_format;
	size_t luma_size = 0, chroma_size = 0, total_size = 0;
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test yuv format
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			w[m] = 1280;
			h[m] = 720;
			stride[m] = 0;
			vstride[m] = 0;
		}
	}
	for (input_format = MEM_PIX_FMT_RGB565; input_format <= MEM_PIX_FMT_RAW24; input_format++) {
		printf("%s [%d:%ld] Start Test format %d.\n", TAG, getpid(), gettid(), input_format);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				format[m] = input_format;
				flags[m] = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);

		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				if ((input_format >= MEM_PIX_FMT_YUV420P) && (input_format <= MEM_PIX_FMT_YUV400)) {
					ASSERT_EQ(get_ycbcr_info(w[m], h[m], format[m], stride[m], vstride[m], &planes,
						&luma_size, &chroma_size, &total_size), 0);
				} else if ((input_format >= MEM_PIX_FMT_RGB565) && (input_format <= MEM_PIX_FMT_NV21)){
					ASSERT_EQ(get_rgb_info(w[m], h[m], format[m], stride[m], vstride[m], &planes, &luma_size), 0);
				} else {
					ASSERT_EQ(get_raw_info(w[m], h[m], format[m], stride[m], vstride[m], &planes, &luma_size), 0);
				}

				ASSERT_EQ(graph_buf.graph_group[m].is_contig, 1);
				for (i = 0; i < planes; i++) {
					if (i == 0) {
						ASSERT_GT(graph_buf.graph_group[m].fd[i], 0);
						ASSERT_GT(graph_buf.graph_group[m].share_id[0], 0);
					} else {
						ASSERT_LT(graph_buf.graph_group[m].fd[i], 0);
						ASSERT_LE(graph_buf.graph_group[m].share_id[i], 0);
					}
					ASSERT_EQ(graph_buf.graph_group[m].size[i], (i == 0) ? luma_size : chroma_size);
					ASSERT_GT(graph_buf.graph_group[m].virt_addr[i], (uint8_t *)0);
					ASSERT_GT(graph_buf.graph_group[m].phys_addr[i], 0ULL);
					if (i > 0) {
						ASSERT_EQ(graph_buf.graph_group[m].virt_addr[i], graph_buf.graph_group[m].virt_addr[0] + luma_size + (i - 1) * chroma_size);
						ASSERT_EQ(graph_buf.graph_group[m].phys_addr[i], graph_buf.graph_group[m].phys_addr[0] + luma_size + (i - 1) * chroma_size);
					}
				}
				ASSERT_EQ(graph_buf.graph_group[m].plane_cnt, planes);
				ASSERT_EQ(graph_buf.graph_group[m].format, input_format);
				ASSERT_EQ(graph_buf.graph_group[m].width, w[m]);
				ASSERT_EQ(graph_buf.graph_group[m].height, h[m]);
				ASSERT_EQ(graph_buf.graph_group[m].stride, stride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].vstride, vstride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].flags, flags[m]);

				compare_get_graphic_buf(&graph_buf.graph_group[m], &info.graph_group[m], info.graph_group[m].plane_cnt);

				ASSERT_EQ(do_sys_command(flags[m] & HB_MEM_USAGE_PRIV_MASK), 0);
				printf("%s Get planes %d luma size %lu, chroma size %lu for format %d stride %d vstride %d.\n",
					TAG, planes, luma_size, chroma_size, format[m], stride[m], vstride[m]);
			}
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			w[m] = 1280;
			h[m] = 720;
			stride[m] = 0;
			vstride[m] = 0;
		}
	}
	for (input_format = MEM_PIX_FMT_RGB565; input_format <= MEM_PIX_FMT_RAW24; input_format++) {
		printf("%s [%d:%ld] Start Test format %d.\n", TAG, getpid(), gettid(), input_format);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				format[m] = input_format;
				flags[m] = HB_MEM_USAGE_CPU_READ_NEVER | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);

		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				if ((input_format >= MEM_PIX_FMT_YUV420P) && (input_format <= MEM_PIX_FMT_YUV400)) {
					ASSERT_EQ(get_ycbcr_info(w[m], h[m], format[m], stride[m], vstride[m], &planes,
						&luma_size, &chroma_size, &total_size), 0);
				} else if ((input_format >= MEM_PIX_FMT_RGB565) && (input_format <= MEM_PIX_FMT_NV21)){
					ASSERT_EQ(get_rgb_info(w[m], h[m], format[m], stride[m], vstride[m], &planes, &luma_size), 0);
				} else {
					ASSERT_EQ(get_raw_info(w[m], h[m], format[m], stride[m], vstride[m], &planes, &luma_size), 0);
				}

				ASSERT_EQ(graph_buf.graph_group[m].is_contig, 1);
				for (i = 0; i < planes; i++) {
					if (i == 0) {
						ASSERT_GT(graph_buf.graph_group[m].fd[i], 0);
						ASSERT_GT(graph_buf.graph_group[m].share_id[0], 0);
					} else {
						ASSERT_LT(graph_buf.graph_group[m].fd[i], 0);
						ASSERT_LE(graph_buf.graph_group[m].share_id[i], 0);
					}
					ASSERT_EQ(graph_buf.graph_group[m].size[i], (i == 0) ? luma_size : chroma_size);
					ASSERT_GT(graph_buf.graph_group[m].virt_addr[i], (uint8_t *)0);
					ASSERT_GT(graph_buf.graph_group[m].phys_addr[i], 0ULL);
					if (i > 0) {
						ASSERT_EQ(graph_buf.graph_group[m].virt_addr[i], graph_buf.graph_group[m].virt_addr[0] + luma_size + (i - 1) * chroma_size);
						ASSERT_EQ(graph_buf.graph_group[m].phys_addr[i], graph_buf.graph_group[m].phys_addr[0] + luma_size + (i - 1) * chroma_size);
					}
				}
				ASSERT_EQ(graph_buf.graph_group[m].plane_cnt, planes);
				ASSERT_EQ(graph_buf.graph_group[m].format, input_format);
				ASSERT_EQ(graph_buf.graph_group[m].width, w[m]);
				ASSERT_EQ(graph_buf.graph_group[m].height, h[m]);
				ASSERT_EQ(graph_buf.graph_group[m].stride, stride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].vstride, vstride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].flags, flags[m]);

				compare_get_graphic_buf(&graph_buf.graph_group[m], &info.graph_group[m], info.graph_group[m].plane_cnt);

				ASSERT_EQ(do_sys_command(flags[m] & HB_MEM_USAGE_PRIV_MASK), 0);
				printf("%s Get planes %d luma size %lu, chroma size %lu for format %d stride %d vstride %d.\n",
					TAG, planes, luma_size, chroma_size, format[m], stride[m], vstride[m]);
			}
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_alloc_graph_group_bitmap) {
	hb_mem_graphic_buf_group_t graph_buf = {0, };
	hb_mem_graphic_buf_group_t info = {0, };
	int32_t planes, i, m;
	size_t luma_size = 0, chroma_size = 0, total_size = 0;
	uint32_t bitmap_max = 0xFF, bitmap;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test yuv format
	for (bitmap = 1U; bitmap <= bitmap_max; bitmap++) {
		printf("%s [%d:%ld] Start Test bitmap %x.\n", TAG, getpid(), gettid(), bitmap);

		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			w[m] = 0;
			h[m] = 0;
			format[m] = 0;
			flags[m] = 0;
			stride[m] = 0;
			vstride[m] = 0;

			if (bitmap & (1u << m)) {
				w[m] = 1280;
				h[m] = 720;
				format[m] = MEM_PIX_FMT_NV12;
				flags[m] = HB_MEM_USAGE_CPU_READ_NEVER;
				stride[m] = 0;
				vstride[m] = 0;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[m].fd[0], &info), 0);
				break;
			}
		}

		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				ASSERT_EQ(get_ycbcr_info(w[m], h[m], format[m], stride[m], vstride[m], &planes,
					&luma_size, &chroma_size, &total_size), 0);

				for (i = 0; i < planes; i++) {
					ASSERT_GT(graph_buf.graph_group[m].fd[i], 0);
					ASSERT_GT(graph_buf.graph_group[m].share_id[i], 0);
					ASSERT_EQ(graph_buf.graph_group[m].size[i], (i == 0) ? luma_size : chroma_size);
					ASSERT_NE(graph_buf.graph_group[m].virt_addr[i], nullptr);
					ASSERT_NE(graph_buf.graph_group[m].phys_addr[i], 0ULL);
				}
				ASSERT_EQ(graph_buf.graph_group[m].plane_cnt, planes);
				ASSERT_EQ(graph_buf.graph_group[m].format, format[m]);
				ASSERT_EQ(graph_buf.graph_group[m].width, w[m]);
				ASSERT_EQ(graph_buf.graph_group[m].height, h[m]);
				ASSERT_EQ(graph_buf.graph_group[m].stride, stride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].vstride, vstride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].flags, flags[m]);

				compare_get_graphic_buf(&graph_buf.graph_group[m], &info.graph_group[m], info.graph_group[m].plane_cnt);

				ASSERT_EQ(do_sys_command(flags[m] & HB_MEM_USAGE_PRIV_MASK), 0);
				printf("%s Get planes %d luma size %lu, chroma size %lu for format %d stride %d vstride %d.\n",
					TAG, planes, luma_size, chroma_size, format[m], stride[m], vstride[m]);
			}
		}
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[m].fd[0]), 0);
				break;
			}
		}
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test yuv format
	for (bitmap = 1U; bitmap <= bitmap_max; bitmap++) {
		printf("%s [%d:%ld] Start Test bitmap %x.\n", TAG, getpid(), gettid(), bitmap);

		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			w[m] = 0;
			h[m] = 0;
			format[m] = 0;
			flags[i] = 0;
			stride[m] = 0;
			vstride[m] = 0;

			if (bitmap & (1u << m)) {
				w[m] = 1280;
				h[m] = 720;
				format[m] = MEM_PIX_FMT_NV12;
				flags[i] = HB_MEM_USAGE_CPU_READ_NEVER;
				stride[m] = 0;
				vstride[m] = 0;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[m].fd[0], &info), 0);
				break;
			}
		}

		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				ASSERT_EQ(get_ycbcr_info(w[m], h[m], format[m], stride[m], vstride[m], &planes,
					&luma_size, &chroma_size, &total_size), 0);

				for (i = 0; i < planes; i++) {
					ASSERT_GT(graph_buf.graph_group[m].fd[i], 0);
					ASSERT_GT(graph_buf.graph_group[m].share_id[i], 0);
					ASSERT_EQ(graph_buf.graph_group[m].size[i], (i == 0) ? luma_size : chroma_size);
					ASSERT_NE(graph_buf.graph_group[m].virt_addr[i], nullptr);
					ASSERT_NE(graph_buf.graph_group[m].phys_addr[i], 0ULL);
				}
				ASSERT_EQ(graph_buf.graph_group[m].plane_cnt, planes);
				ASSERT_EQ(graph_buf.graph_group[m].format, format[m]);
				ASSERT_EQ(graph_buf.graph_group[m].width, w[m]);
				ASSERT_EQ(graph_buf.graph_group[m].height, h[m]);
				ASSERT_EQ(graph_buf.graph_group[m].stride, stride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].vstride, vstride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].flags, flags[m]);

				compare_get_graphic_buf(&graph_buf.graph_group[m], &info.graph_group[m], info.graph_group[m].plane_cnt);

				ASSERT_EQ(do_sys_command(flags[m] & HB_MEM_USAGE_PRIV_MASK), 0);
				printf("%s Get planes %d luma size %lu, chroma size %lu for format %d stride %d vstride %d.\n",
					TAG, planes, luma_size, chroma_size, format[m], stride[m], vstride[m]);
			}
		}
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[m].fd[0]), 0);
				break;
			}
		}
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_import_graph_group_bitmap) {
	hb_mem_graphic_buf_group_t graph_buf = {0, };
	hb_mem_graphic_buf_group_t info = {0, };
	hb_mem_graphic_buf_group_t out_buf = {0, };
	int32_t planes, i, m;
	size_t luma_size = 0, chroma_size = 0, total_size = 0;
	uint32_t bitmap_max = 0xFF, bitmap;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test yuv format
	for (bitmap = 1U; bitmap <= bitmap_max; bitmap++) {
		printf("%s [%d:%ld] Start Test bitmap %x.\n", TAG, getpid(), gettid(), bitmap);

		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			w[m] = 0;
			h[m] = 0;
			format[m] = 0;
			flags[m] = 0;
			stride[m] = 0;
			vstride[m] = 0;

			if (bitmap & (1u << m)) {
				w[m] = 1280;
				h[m] = 720;
				format[m] = MEM_PIX_FMT_NV12;
				flags[m] = HB_MEM_USAGE_CPU_READ_NEVER;
				stride[m] = 0;
				vstride[m] = 0;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_import_graph_buf_group(&graph_buf, &out_buf), (int32_t)0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				ASSERT_EQ(hb_mem_get_graph_buf_group(out_buf.graph_group[m].fd[0], &info), 0);
				break;
			}
		}

		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				ASSERT_EQ(get_ycbcr_info(w[m], h[m], format[m], stride[m], vstride[m], &planes,
					&luma_size, &chroma_size, &total_size), 0);

				for (i = 0; i < planes; i++) {
					ASSERT_GT(out_buf.graph_group[m].fd[i], 0);
					ASSERT_GT(out_buf.graph_group[m].share_id[i], 0);
					ASSERT_EQ(out_buf.graph_group[m].size[i], (i == 0) ? luma_size : chroma_size);
					ASSERT_NE(out_buf.graph_group[m].virt_addr[i], nullptr);
					ASSERT_NE(out_buf.graph_group[m].phys_addr[i], 0ULL);
				}
				ASSERT_EQ(out_buf.graph_group[m].plane_cnt, planes);
				ASSERT_EQ(out_buf.graph_group[m].format, format[m]);
				ASSERT_EQ(out_buf.graph_group[m].width, w[m]);
				ASSERT_EQ(out_buf.graph_group[m].height, h[m]);
				ASSERT_EQ(out_buf.graph_group[m].stride, stride[m]);
				ASSERT_EQ(out_buf.graph_group[m].vstride, vstride[m]);
				ASSERT_EQ(out_buf.graph_group[m].flags, flags[m]);

				compare_get_graphic_buf(&out_buf.graph_group[m], &info.graph_group[m], info.graph_group[m].plane_cnt);

				ASSERT_EQ(do_sys_command(flags[m] & HB_MEM_USAGE_PRIV_MASK), 0);
				printf("%s Get planes %d luma size %lu, chroma size %lu for format %d stride %d vstride %d.\n",
					TAG, planes, luma_size, chroma_size, format[m], stride[m], vstride[m]);
			}
		}
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[m].fd[0]), 0);
				ASSERT_EQ(hb_mem_free_buf(out_buf.graph_group[m].fd[0]), 0);
				break;
			}
		}
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_get_graph_buf_group_with_vaddr_bitmap) {
	hb_mem_graphic_buf_group_t graph_buf = {0, };
	hb_mem_graphic_buf_group_t info = {0, };
	int32_t planes, i, m;
	size_t luma_size = 0, chroma_size = 0, total_size = 0;
	uint32_t bitmap_max = 0xFF, bitmap;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test yuv format
	for (bitmap = 1U; bitmap <= bitmap_max; bitmap++) {
		printf("%s [%d:%ld] Start Test bitmap %x.\n", TAG, getpid(), gettid(), bitmap);

		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			w[m] = 0;
			h[m] = 0;
			format[m] = 0;
			flags[m] = 0;
			stride[m] = 0;
			vstride[m] = 0;

			if (bitmap & (1u << m)) {
				w[m] = 1280;
				h[m] = 720;
				format[m] = MEM_PIX_FMT_NV12;
				flags[m] = HB_MEM_USAGE_CPU_READ_NEVER;
				stride[m] = 0;
				vstride[m] = 0;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr((uint64_t)graph_buf.graph_group[m].virt_addr[0], &info), 0);
				break;
			}
		}

		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				ASSERT_EQ(get_ycbcr_info(w[m], h[m], format[m], stride[m], vstride[m], &planes,
					&luma_size, &chroma_size, &total_size), 0);

				for (i = 0; i < planes; i++) {
					ASSERT_GT(graph_buf.graph_group[m].fd[i], 0);
					ASSERT_GT(graph_buf.graph_group[m].share_id[i], 0);
					ASSERT_EQ(graph_buf.graph_group[m].size[i], (i == 0) ? luma_size : chroma_size);
					ASSERT_NE(graph_buf.graph_group[m].virt_addr[i], nullptr);
					ASSERT_NE(graph_buf.graph_group[m].phys_addr[i], 0ULL);
				}
				ASSERT_EQ(graph_buf.graph_group[m].plane_cnt, planes);
				ASSERT_EQ(graph_buf.graph_group[m].format, format[m]);
				ASSERT_EQ(graph_buf.graph_group[m].width, w[m]);
				ASSERT_EQ(graph_buf.graph_group[m].height, h[m]);
				ASSERT_EQ(graph_buf.graph_group[m].stride, stride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].vstride, vstride[m]);
				ASSERT_EQ(graph_buf.graph_group[m].flags, flags[m]);

				compare_get_graphic_buf(&graph_buf.graph_group[m], &info.graph_group[m], info.graph_group[m].plane_cnt);

				ASSERT_EQ(do_sys_command(flags[m] & HB_MEM_USAGE_PRIV_MASK), 0);
				printf("%s Get planes %d luma size %lu, chroma size %lu for format %d stride %d vstride %d.\n",
					TAG, planes, luma_size, chroma_size, format[m], stride[m], vstride[m]);
			}
		}
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[m].fd[0]), 0);
				break;
			}
		}
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_inc_graph_buf_group_consume_cnt_bitmap) {
	hb_mem_graphic_buf_group_t graph_buf = {0, };
	int32_t m;
	uint32_t bitmap_max = 0xFF, bitmap;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test yuv format
	for (bitmap = 1U; bitmap <= bitmap_max; bitmap++) {
		printf("%s [%d:%ld] Start Test bitmap %x.\n", TAG, getpid(), gettid(), bitmap);

		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			w[m] = 0;
			h[m] = 0;
			format[m] = 0;
			flags[m] = 0;
			stride[m] = 0;
			vstride[m] = 0;

			if (bitmap & (1u << m)) {
				w[m] = 1280;
				h[m] = 720;
				format[m] = MEM_PIX_FMT_NV12;
				flags[m] = HB_MEM_USAGE_CPU_READ_NEVER;
				stride[m] = 0;
				vstride[m] = 0;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&graph_buf), 0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				ASSERT_EQ(hb_mem_dec_consume_cnt(graph_buf.graph_group[m].fd[0]), 0);
				ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[m].fd[0]), 0);
				break;
			}
		}
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}


TEST_F(MemApiTest, test_hb_mem_get_graphic_buf_group) {
	int32_t fd;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_common_buf_t com_info = {0, };
	hb_mem_graphic_buf_group_t graph_buf_group = {0, };
	hb_mem_graphic_buf_group_t info = {0, };
	int32_t planes, i;
	size_t luma_size, chroma_size, total_size;
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	// test before open
	fd = -1;
	ASSERT_EQ(hb_mem_get_graph_buf_group(fd, &info), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	ASSERT_EQ(hb_mem_get_graph_buf_group(fd, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_graph_buf_group(fd, &info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(fd, &info), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test output informations
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			w[i] = 1280;
			h[i] = 720;
			format[i] = MEM_PIX_FMT_NV12;
			flags[i] = HB_MEM_USAGE_CPU_READ_NEVER;
			stride[i] = 0;
			vstride[i] = 0;
		}
	}
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf_group.graph_group[0].fd[0], &info), 0);
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			ASSERT_EQ(get_ycbcr_info(w[i], h[i], format[i], stride[i], vstride[i], &planes,
				&luma_size, &chroma_size, &total_size), 0);
			ASSERT_EQ(graph_buf_group.graph_group[i].plane_cnt, planes);
			ASSERT_EQ(graph_buf_group.graph_group[i].format, format[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].width, w[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].height, h[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].stride, stride[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].vstride, vstride[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].stride, stride[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].flags, flags[i]);
			for (int j = 0; j < graph_buf_group.graph_group[i].plane_cnt; j++) {
				ASSERT_GE(graph_buf_group.graph_group[i].fd[j], 0);
				ASSERT_GE(graph_buf_group.graph_group[i].share_id[j], 0);
				ASSERT_EQ(graph_buf_group.graph_group[i].size[j], (j == 0) ? luma_size : chroma_size);
				ASSERT_GT(graph_buf_group.graph_group[i].virt_addr[j], (uint8_t *)0);
				ASSERT_GT(graph_buf_group.graph_group[i].phys_addr[j], 0ULL);
			}
			for (int j = 0; j < graph_buf_group.graph_group[i].plane_cnt; j++) {
				ASSERT_EQ(hb_mem_get_graph_buf(graph_buf_group.graph_group[i].fd[j], &graph_buf), 0);
				compare_get_graphic_buf(&graph_buf_group.graph_group[i], &graph_buf, graph_buf_group.graph_group[i].plane_cnt);
				ASSERT_EQ(hb_mem_get_com_buf(graph_buf_group.graph_group[i].fd[0], &com_info), (int32_t)HB_MEM_ERR_INVALID_FD);
				ASSERT_EQ(do_sys_command(flags[i] & HB_MEM_USAGE_PRIV_MASK), 0);
			}
		}
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test open module again
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf_group.graph_group[0].fd[0], &info), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf_group.graph_group[0].fd[0], &info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	fd = -1;
	ASSERT_EQ(hb_mem_get_graph_buf_group(fd, &info), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	ASSERT_EQ(hb_mem_get_graph_buf_group(fd, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_graph_buf_group(fd, &info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(fd, &info), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test output informations
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			w[i] = 1280;
			h[i] = 720;
			format[i] = MEM_PIX_FMT_NV12;
			flags[i] = HB_MEM_USAGE_CPU_READ_NEVER;
			stride[i] = 0;
			vstride[i] = 0;
		}
	}
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf_group.graph_group[0].fd[0], &info), 0);
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			ASSERT_EQ(get_ycbcr_info(w[i], h[i], format[i], stride[i], vstride[i], &planes,
				&luma_size, &chroma_size, &total_size), 0);
			ASSERT_EQ(graph_buf_group.graph_group[i].plane_cnt, planes);
			ASSERT_EQ(graph_buf_group.graph_group[i].format, format[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].width, w[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].height, h[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].stride, stride[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].vstride, vstride[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].stride, stride[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].flags, flags[i]);
			for (int j = 0; j < graph_buf_group.graph_group[i].plane_cnt; j++) {
				ASSERT_GE(graph_buf_group.graph_group[i].fd[j], 0);
				ASSERT_GE(graph_buf_group.graph_group[i].share_id[j], 0);
				ASSERT_EQ(graph_buf_group.graph_group[i].size[j], (j == 0) ? luma_size : chroma_size);
				ASSERT_GT(graph_buf_group.graph_group[i].virt_addr[j], (uint8_t *)0);
				ASSERT_GT(graph_buf_group.graph_group[i].phys_addr[j], 0ULL);
			}
			for (int j = 0; j < graph_buf_group.graph_group[i].plane_cnt; j++) {
				ASSERT_EQ(hb_mem_get_graph_buf(graph_buf_group.graph_group[i].fd[j], &graph_buf), 0);
				compare_get_graphic_buf(&graph_buf_group.graph_group[i], &graph_buf, graph_buf_group.graph_group[i].plane_cnt);
				ASSERT_EQ(hb_mem_get_com_buf(graph_buf_group.graph_group[i].fd[0], &com_info), (int32_t)HB_MEM_ERR_INVALID_FD);
				ASSERT_EQ(do_sys_command(flags[i] & HB_MEM_USAGE_PRIV_MASK), 0);
			}
		}
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test open module again
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf_group.graph_group[0].fd[0], &info), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	// test after close
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf_group.graph_group[0].fd[0], &info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_import_graph_buf_group_invalid_parameters) {
	int32_t format_test = MEM_PIX_FMT_NV12;
	int32_t planes, i, j;
	size_t luma_size, chroma_size, total_size;
	hb_mem_graphic_buf_group_t in_buf = {0, };
	hb_mem_graphic_buf_group_t out_buf = {0, };
	hb_mem_graphic_buf_group_t tmp_buf = {0, };
	uint32_t bitmap = 0xFFu;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	// test before open
	ASSERT_EQ(hb_mem_import_graph_buf_group(NULL, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_import_graph_buf_group(&in_buf, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_import_graph_buf_group(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_import_graph_buf_group(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// test invalid informations for uncontiguous buffer
	for (format_test = MEM_PIX_FMT_RGB565; format_test <= MEM_PIX_FMT_RAW24; format_test++) {
		printf("%s [%d:%ld] Start Test format %d for uncontiguous buffer.\n", TAG, getpid(), gettid(), format_test);
		for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
			if (bitmap & (1u << i)) {
				w[i] = 1280;
				h[i] = 720;
				format[i] = format_test;
				flags[i] = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
				stride[i] = 0;
				vstride[i] = 0;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &in_buf, bitmap),
				(int32_t)0);

		for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
			if (bitmap & (1u << i)) {
				if ((format_test >= MEM_PIX_FMT_YUV420P) && (format_test <= MEM_PIX_FMT_YUV400)) {
					ASSERT_EQ(get_ycbcr_info(w[i], h[i], format[i], stride[i], vstride[i], &planes,
						&luma_size, &chroma_size, &total_size), 0);
				} else if ((format_test >= MEM_PIX_FMT_RGB565) && (format_test <= MEM_PIX_FMT_NV21)){
					ASSERT_EQ(get_rgb_info(w[i], h[i], format[i], stride[i], vstride[i], &planes, &luma_size), 0);
				} else {
					ASSERT_EQ(get_raw_info(w[i], h[i], format[i], stride[i], vstride[i], &planes, &luma_size), 0);
				}

				tmp_buf = in_buf;
				tmp_buf.graph_group[i].width = 0;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				tmp_buf = in_buf;
				tmp_buf.graph_group[i].height = 0;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				tmp_buf = in_buf;
				tmp_buf.graph_group[i].format = MEM_PIX_FMT_NONE;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				tmp_buf = in_buf;
				tmp_buf.graph_group[i].format = MEM_PIX_FMT_TOTAL;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				tmp_buf = in_buf;
				tmp_buf.graph_group[i].stride = 1;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				tmp_buf = in_buf;
				tmp_buf.graph_group[i].vstride = 1;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				tmp_buf = in_buf;
				tmp_buf.graph_group[i].plane_cnt = planes - 1;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				tmp_buf = in_buf;
				tmp_buf.graph_group[i].plane_cnt = planes + 1;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				tmp_buf = in_buf;
				tmp_buf.graph_group[i].plane_cnt = MAX_GRAPHIC_BUF_COMP + 1;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				tmp_buf.bit_map = 0;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				tmp_buf.group_id = -1;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				//tmp_buf = in_buf;
				//tmp_buf.graph_group[i].flags = 0;
				//ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

				for (j = 0; j < planes; j++) {
					tmp_buf = in_buf;
					tmp_buf.graph_group[i].phys_addr[j] = 0ULL;
					ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
					tmp_buf = in_buf;
					tmp_buf.graph_group[i].phys_addr[j] = in_buf.graph_group[i].phys_addr[j] - 1;
					ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
					tmp_buf = in_buf;
					tmp_buf.graph_group[i].share_id[j] = 0;
					ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
					tmp_buf = in_buf;
					tmp_buf.graph_group[i].size[j] = 0;
					ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				}
			}
		}

		ASSERT_EQ(hb_mem_free_buf(in_buf.graph_group[0].fd[0]), (int32_t)0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	}

	// test invalid informations for contiguous buffer
	for (format_test = MEM_PIX_FMT_RGB565; format_test <= MEM_PIX_FMT_RAW24; format_test++) {
		printf("%s [%d:%ld] Start Test format %d for contiguous buffer.\n", TAG, getpid(), gettid(), format_test);
		for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
			if (bitmap & (1u << i)) {
				w[i] = 1280;
				h[i] = 720;
				format[i] = format_test;
				flags[i] = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
						HB_MEM_USAGE_CACHED | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
				stride[i] = 0;
				vstride[i] = 0;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &in_buf, bitmap),
				(int32_t)0);

		for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
			if (bitmap & (1u << i)) {
				ASSERT_EQ(in_buf.graph_group[i].is_contig, 1);
				if ((format_test >= MEM_PIX_FMT_YUV420P) && (format_test <= MEM_PIX_FMT_YUV400)) {
					ASSERT_EQ(get_ycbcr_info(w[i], h[i], format[i], stride[i], vstride[i], &planes,
						&luma_size, &chroma_size, &total_size), 0);
				} else if ((format_test >= MEM_PIX_FMT_RGB565) && (format_test <= MEM_PIX_FMT_NV21)){
					ASSERT_EQ(get_rgb_info(w[i], h[i], format[i], stride[i], vstride[i], &planes, &luma_size), 0);
				} else {
					ASSERT_EQ(get_raw_info(w[i], h[i], format[i], stride[i], vstride[i], &planes, &luma_size), 0);
				}

				tmp_buf = in_buf;
				tmp_buf.graph_group[i].width = 0;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				tmp_buf = in_buf;
				tmp_buf.graph_group[i].height = 0;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				tmp_buf = in_buf;
				tmp_buf.graph_group[i].format = MEM_PIX_FMT_NONE;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				tmp_buf = in_buf;
				tmp_buf.graph_group[i].format = MEM_PIX_FMT_TOTAL;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				tmp_buf = in_buf;
				tmp_buf.graph_group[i].stride = 1;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				tmp_buf = in_buf;
				tmp_buf.graph_group[i].vstride = 1;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				tmp_buf = in_buf;
				tmp_buf.graph_group[i].plane_cnt = planes - 1;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				tmp_buf = in_buf;
				tmp_buf.graph_group[i].plane_cnt = planes + 1;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				tmp_buf = in_buf;
				tmp_buf.graph_group[i].plane_cnt = MAX_GRAPHIC_BUF_COMP + 1;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				tmp_buf.bit_map = 0;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				tmp_buf.group_id = -1;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				//tmp_buf = in_buf;
				//tmp_buf.graph_group[i].flags = 0;
				//ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

				planes = 1;
				for (j = 0; j < planes; j++) {
					tmp_buf = in_buf;
					tmp_buf.graph_group[i].phys_addr[j] = 0ULL;
					ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
					tmp_buf = in_buf;
					tmp_buf.graph_group[i].phys_addr[j] = in_buf.graph_group[i].phys_addr[j] - 1;
					ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
					tmp_buf = in_buf;
					if (in_buf.graph_group[i].is_contig != 0) {
						tmp_buf.graph_group[i].share_id[0] = -1;
					} else {
						tmp_buf.graph_group[i].share_id[j] = -1;
					}
					ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
					tmp_buf = in_buf;
					tmp_buf.graph_group[i].size[j] = 0;
					ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
					tmp_buf = in_buf;
					tmp_buf.graph_group[i].is_contig = in_buf.graph_group[i].is_contig == 1 ? 0 : 1;
					ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
				}
			}
		}

		ASSERT_EQ(hb_mem_free_buf(in_buf.graph_group[0].fd[0]), (int32_t)0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_import_graph_buf_group(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_import_graph_buf_group_fork_invalid_parameters) {
	int32_t format_test = MEM_PIX_FMT_NV12;
	int32_t planes, i, j;
	size_t luma_size, chroma_size, total_size;
	uint32_t bitmap = 0xFFu;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t sd[2];
	int32_t status;
	pid_t child;
	int32_t ret = 0;

	for (format_test = MEM_PIX_FMT_RGB565; format_test <= MEM_PIX_FMT_RAW24; format_test++) {
		printf("%s [%d:%ld] Start Test format %d for uncontiguous buffer.\n", TAG, getpid(), gettid(), format_test);
		for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
			if (bitmap & (1u << i)) {
				w[i] = 1280;
				h[i] = 720;
				format[i] = format_test;
				flags[i] = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
				stride[i] = 0;
				vstride[i] = 0;
			}
		}
		socketpair(AF_UNIX, SOCK_STREAM, 0, sd);
		child = fork();
		if (child < 0) {
			printf("%s [%d:%d] Fail to create child process!\n",
				TAG, getpid(), getppid());
			exit(1);
		} else if (child == 0) {
			hb_mem_graphic_buf_group_t recv_buf = {0, };
			hb_mem_graphic_buf_group_t out_buf = {0, };
			hb_mem_graphic_buf_group_t tmp_buf = {0, };
			struct msghdr msg;
			struct iovec io;

			close(sd[1]);
			memset(&msg, 0x00, sizeof(msg));
			msg.msg_name = NULL;
			msg.msg_namelen = 0;
			msg.msg_iov = &io;
			msg.msg_iovlen = 1;

			io.iov_base = &recv_buf;
			io.iov_len = sizeof(recv_buf);

			ret = recvmsg(sd[0], &msg, 0);
			ASSERT_NE(ret, 0);

			ASSERT_EQ(hb_mem_module_open(), 0);

			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					if ((format_test >= MEM_PIX_FMT_YUV420P) && (format_test <= MEM_PIX_FMT_YUV400)) {
						ASSERT_EQ(get_ycbcr_info(w[i], h[i], format[i], stride[i], vstride[i], &planes,
							&luma_size, &chroma_size, &total_size), 0);
					} else if ((format_test >= MEM_PIX_FMT_RGB565) && (format_test <= MEM_PIX_FMT_NV21)){
						ASSERT_EQ(get_rgb_info(w[i], h[i], format[i], stride[i], vstride[i], &planes, &luma_size), 0);
					} else {
						ASSERT_EQ(get_raw_info(w[i], h[i], format[i], stride[i], vstride[i], &planes, &luma_size), 0);
					}

					tmp_buf = recv_buf;
					tmp_buf.graph_group[i].width = 0;
					ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
					tmp_buf = recv_buf;
					tmp_buf.graph_group[i].height = 0;
					ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
					tmp_buf = recv_buf;
					tmp_buf.graph_group[i].format = MEM_PIX_FMT_NONE;
					ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
					tmp_buf = recv_buf;
					tmp_buf.graph_group[i].format = MEM_PIX_FMT_TOTAL;
					ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
					tmp_buf = recv_buf;
					tmp_buf.graph_group[i].stride = 1;
					ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
					tmp_buf = recv_buf;
					tmp_buf.graph_group[i].vstride = 1;
					ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
					tmp_buf = recv_buf;
					tmp_buf.graph_group[i].plane_cnt = planes - 1;
					ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
					tmp_buf = recv_buf;
					tmp_buf.graph_group[i].plane_cnt = planes + 1;
					ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
					tmp_buf = recv_buf;
					tmp_buf.graph_group[i].plane_cnt = MAX_GRAPHIC_BUF_COMP + 1;
					ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
					ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
					tmp_buf.bit_map = 0;
					ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
					tmp_buf.group_id = -1;
					ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

					for (j = 0; j < planes; j++) {
						tmp_buf = recv_buf;
						tmp_buf.graph_group[i].phys_addr[j] = 0ULL;
						ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
						tmp_buf = recv_buf;
						tmp_buf.graph_group[i].phys_addr[j] = recv_buf.graph_group[i].phys_addr[j] - 1;
						ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
						tmp_buf = recv_buf;
						tmp_buf.graph_group[i].share_id[j] = 0;
						ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
						tmp_buf = recv_buf;
						tmp_buf.graph_group[i].size[j] = 0;
						ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
						tmp_buf = recv_buf;
						tmp_buf.graph_group[i].is_contig = recv_buf.graph_group[i].is_contig == 1 ? 0 : 1;
						ASSERT_EQ(hb_mem_import_graph_buf_group(&tmp_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
					}
				}
			}
			ASSERT_EQ(hb_mem_module_close(), 0);

			ret = sendmsg(sd[0], &msg, 0);
			ASSERT_NE(ret, 0);
			close(sd[0]);

			exit(0);
		} else {
			hb_mem_graphic_buf_group_t in_buf = {0, };
			hb_mem_graphic_buf_group_t recv_buf = {0, };
			struct msghdr msg;
			struct iovec io;

			close(sd[0]);

			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &in_buf, bitmap),
				(int32_t)0);

			memset(&msg, 0x00, sizeof(msg));
			msg.msg_name = NULL;
			msg.msg_namelen = 0;
			msg.msg_iov = &io;
			msg.msg_iovlen = 1;

			io.iov_base = &in_buf;
			io.iov_len = sizeof(in_buf);

			ret = sendmsg(sd[1], &msg, 0);
			ASSERT_NE(ret, 0);

			io.iov_base = &recv_buf;
			io.iov_len = sizeof(recv_buf);
			ret = recvmsg(sd[1], &msg, 0);
			printf("%s [%d:%d] parent recv msg 2\n", TAG, getpid(), getppid());

			ASSERT_EQ(hb_mem_free_buf(in_buf.graph_group[0].fd[0]), (int32_t)0);
			ASSERT_EQ(hb_mem_module_close(), 0);
			waitpid(child, &status, 0);
			close(sd[1]);
		}
	}
}

TEST_F(MemApiTest, test_hb_mem_import_graph_buf_group_fork_bitmap) {
	int32_t i, m;
	uint32_t bitmap = 0xFFu, bitmap_max = 0xFFU;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t sd[2];
	int32_t status;
	pid_t child;
	int32_t ret = 0;

	for (bitmap = 1U; bitmap <= bitmap_max; bitmap++) {
		for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
			if (bitmap & (1u << i)) {
				w[i] = 1280;
				h[i] = 720;
				format[i] = MEM_PIX_FMT_NV12;
				flags[i] = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
				stride[i] = 0;
				vstride[i] = 0;
			}
		}
		socketpair(AF_UNIX, SOCK_STREAM, 0, sd);
		child = fork();
		if (child < 0) {
			printf("%s [%d:%d] Fail to create child process!\n",
				TAG, getpid(), getppid());
			exit(1);
		} else if (child == 0) {
			hb_mem_graphic_buf_group_t recv_buf = {0, };
			hb_mem_graphic_buf_group_t out_buf = {0, };
			struct msghdr msg;
			struct iovec io;

			close(sd[1]);
			memset(&msg, 0x00, sizeof(msg));
			msg.msg_name = NULL;
			msg.msg_namelen = 0;
			msg.msg_iov = &io;
			msg.msg_iovlen = 1;

			io.iov_base = &recv_buf;
			io.iov_len = sizeof(recv_buf);

			ret = recvmsg(sd[0], &msg, 0);
			ASSERT_NE(ret, 0);

			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_import_graph_buf_group(&recv_buf, &out_buf), (int32_t)0);
			for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
				if (bitmap & (1u << m)) {
					ASSERT_EQ(hb_mem_free_buf(out_buf.graph_group[m].fd[0]), 0);
					break;
				}
			}
			ASSERT_EQ(hb_mem_module_close(), 0);

			ret = sendmsg(sd[0], &msg, 0);
			ASSERT_NE(ret, 0);
			close(sd[0]);

			exit(0);
		} else {
			hb_mem_graphic_buf_group_t in_buf = {0, };
			hb_mem_graphic_buf_group_t recv_buf = {0, };
			struct msghdr msg;
			struct iovec io;

			close(sd[0]);

			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &in_buf, bitmap),
				(int32_t)0);

			memset(&msg, 0x00, sizeof(msg));
			msg.msg_name = NULL;
			msg.msg_namelen = 0;
			msg.msg_iov = &io;
			msg.msg_iovlen = 1;

			io.iov_base = &in_buf;
			io.iov_len = sizeof(in_buf);

			ret = sendmsg(sd[1], &msg, 0);
			ASSERT_NE(ret, 0);

			io.iov_base = &recv_buf;
			io.iov_len = sizeof(recv_buf);
			ret = recvmsg(sd[1], &msg, 0);
			printf("%s [%d:%d] parent recv msg 2\n", TAG, getpid(), getppid());

			for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
				if (bitmap & (1u << m)) {
					ASSERT_EQ(hb_mem_free_buf(in_buf.graph_group[m].fd[0]), 0);
					break;
				}
			}
			ASSERT_EQ(hb_mem_module_close(), 0);
			waitpid(child, &status, 0);
			close(sd[1]);
		}
	}
}

TEST_F(MemApiTest, test_hb_mem_import_graph_buf_group_internal_thread) {
	int32_t format_test;
	int32_t planes, i;
	size_t luma_size, chroma_size, total_size;
	hb_mem_graphic_buf_group_t in_buf = {0, };
	hb_mem_graphic_buf_group_t out_buf = {0, };
	hb_mem_graphic_buf_group_t out_buf2 = {0, };
	hb_mem_graphic_buf_group_t in_info = {0, };
	hb_mem_graphic_buf_group_t out_info = {0, };
	uint32_t bitmap = 0xFFu;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	// test internal-thread case 1
	for (format_test = MEM_PIX_FMT_RGB565; format_test <= MEM_PIX_FMT_RAW24; format_test++) {
		printf("%s [%d:%ld] Start Test format %d case 1.\n", TAG, getpid(), gettid(), format_test);
		ASSERT_EQ(hb_mem_module_open(), 0);
		for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
			if (bitmap & (1u << i)) {
				w[i] = 1280;
				h[i] = 720;
				format[i] = format_test;
				flags[i] = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
				stride[i] = 0;
				vstride[i] = 0;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &in_buf, bitmap),
				(int32_t)0);
		for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
			if (bitmap & (1u << i)) {
				if ((format_test >= MEM_PIX_FMT_YUV420P) && (format_test <= MEM_PIX_FMT_YUV400)) {
					ASSERT_EQ(get_ycbcr_info(w[i], h[i], format[i], stride[i], vstride[i], &planes,
						&luma_size, &chroma_size, &total_size), 0);
				} else if ((format_test >= MEM_PIX_FMT_RGB565) && (format_test <= MEM_PIX_FMT_NV21)){
					ASSERT_EQ(get_rgb_info(w[i], h[i], format[i], stride[i], vstride[i], &planes, &luma_size), 0);
				} else {
					ASSERT_EQ(get_raw_info(w[i], h[i], format[i], stride[i], vstride[i], &planes, &luma_size), 0);
				}
			}
		}

		ASSERT_EQ(hb_mem_get_graph_buf_group(in_buf.graph_group[0].fd[0], &in_info), 0);
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);

		// test import operation
		ASSERT_EQ(hb_mem_import_graph_buf_group(&in_buf, &out_buf), (int32_t)0);
		compare_import_graphic_buf_group(&in_buf, &out_buf);
		printf("hb_mem_import_graph_buf_group test done\n");

		// free previous buffer
		ASSERT_EQ(hb_mem_free_buf(in_buf.graph_group[0].fd[0]), 0);
		// get new com info
		ASSERT_EQ(hb_mem_get_graph_buf_group(out_buf.graph_group[0].fd[0], &out_info), 0);
		compare_get_graphic_buf_group(&out_buf, &out_info);

		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(out_buf.graph_group[0].fd[0]), 0);
		ASSERT_NE(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);

		ASSERT_EQ(hb_mem_module_close(), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	}

	// test internal-thread case 2
	for (format_test = MEM_PIX_FMT_RGB565; format_test <= MEM_PIX_FMT_RAW24; format_test++) {
		// test open module again
		printf("%s [%d:%ld] Start Test format %d case 2.\n", TAG, getpid(), gettid(), format_test);
		ASSERT_EQ(hb_mem_import_graph_buf_group(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_import_graph_buf_group(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

		for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
			if (bitmap & (1u << i)) {
				w[i] = 1280;
				h[i] = 720;
				format[i] = format_test;
				flags[i] = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
				stride[i] = 0;
				vstride[i] = 0;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &in_buf, bitmap),
				(int32_t)0);
		for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
			if (bitmap & (1u << i)) {
				if ((format_test >= MEM_PIX_FMT_YUV420P) && (format_test <= MEM_PIX_FMT_YUV400)) {
					ASSERT_EQ(get_ycbcr_info(w[i], h[i], format[i], stride[i], vstride[i], &planes,
						&luma_size, &chroma_size, &total_size), 0);
				} else if ((format_test >= MEM_PIX_FMT_RGB565) && (format_test <= MEM_PIX_FMT_NV21)){
					ASSERT_EQ(get_rgb_info(w[i], h[i], format[i], stride[i], vstride[i], &planes, &luma_size), 0);
				} else {
					ASSERT_EQ(get_raw_info(w[i], h[i], format[i], stride[i], vstride[i], &planes, &luma_size), 0);
				}

				ASSERT_EQ(do_sys_command(flags[i] & HB_MEM_USAGE_PRIV_MASK), 0);
				printf("%s [%d:%ld] Import first.\n", TAG, getpid(), gettid());
				in_buf.graph_group[i].offset[0] = in_buf.graph_group[i].size[0]/2;
				in_buf.graph_group[i].offset[1] = in_buf.graph_group[i].size[1]/2;
				in_buf.graph_group[i].offset[2] = in_buf.graph_group[i].size[2]/2;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&in_buf, &out_buf), (int32_t)0);
				compare_import_graphic_buf_group(&in_buf, &out_buf);

				printf("%s [%d:%ld] Import Second.\n", TAG, getpid(), gettid());
				in_buf.graph_group[i].offset[0] = in_buf.graph_group[i].size[0]/3;
				in_buf.graph_group[i].offset[1] = in_buf.graph_group[i].size[1]/3;
				in_buf.graph_group[i].offset[2] = in_buf.graph_group[i].size[2]/3;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&in_buf, &out_buf2), (int32_t)0);
				compare_import_graphic_buf_group(&in_buf, &out_buf2);

				ASSERT_EQ(hb_mem_free_buf(out_buf.graph_group[i].fd[0]), 0);
				ASSERT_EQ(do_sys_command(flags[i] & HB_MEM_USAGE_PRIV_MASK), 0);
				ASSERT_EQ(hb_mem_free_buf(out_buf2.graph_group[i].fd[0]), 0);
				ASSERT_EQ(do_sys_command(flags[i] & HB_MEM_USAGE_PRIV_MASK), 0);
			}
		}
		ASSERT_EQ(hb_mem_free_buf(in_buf.graph_group[0].fd[0]), 0);
		ASSERT_NE(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);

		ASSERT_EQ(hb_mem_module_close(), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	}

	// test internal-thread case 3
	for (format_test = MEM_PIX_FMT_RGB565; format_test <= MEM_PIX_FMT_RAW24; format_test++) {
		// test open module again
		printf("%s [%d:%ld] Start Test format %d case 3.\n", TAG, getpid(), gettid(), format_test);
		ASSERT_EQ(hb_mem_import_graph_buf_group(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_import_graph_buf_group(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

		for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
			if (bitmap & (1u << i)) {
				w[i] = 1280;
				h[i] = 720;
				format[i] = format_test;
				flags[i] = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
				stride[i] = 0;
				vstride[i] = 0;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &in_buf, bitmap),
				(int32_t)0);
		for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
			if (bitmap & (1u << i)) {
				if ((format_test >= MEM_PIX_FMT_YUV420P) && (format_test <= MEM_PIX_FMT_YUV400)) {
					ASSERT_EQ(get_ycbcr_info(w[i], h[i], format[i], stride[i], vstride[i], &planes,
						&luma_size, &chroma_size, &total_size), 0);
				} else if ((format_test >= MEM_PIX_FMT_RGB565) && (format_test <= MEM_PIX_FMT_NV21)){
					ASSERT_EQ(get_rgb_info(w[i], h[i], format[i], stride[i], vstride[i], &planes, &luma_size), 0);
				} else {
					ASSERT_EQ(get_raw_info(w[i], h[i], format[i], stride[i], vstride[i], &planes, &luma_size), 0);
				}

			}
		}
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		printf("%s [%d:%ld] Import first.\n", TAG, getpid(), gettid());

		ASSERT_EQ(hb_mem_import_graph_buf_group(&in_buf, &out_buf), (int32_t)0);
		compare_import_graphic_buf_group(&in_buf, &out_buf);
		printf("%s [%d:%ld] Import Second.\n", TAG, getpid(), gettid());
		ASSERT_EQ(hb_mem_import_graph_buf_group(&out_buf, &out_buf2), (int32_t)0);
		compare_import_graphic_buf_group(&out_buf, &out_buf2);
		ASSERT_EQ(hb_mem_free_buf(out_buf2.graph_group[0].fd[0]), 0);
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(out_buf.graph_group[0].fd[0]), 0);
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(in_buf.graph_group[0].fd[0]), 0);
		ASSERT_NE(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);


		ASSERT_EQ(hb_mem_module_close(), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	}

	// test after close
	ASSERT_EQ(hb_mem_import_graph_buf_group(&in_buf, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_get_graphic_buf_group_with_vaddr) {
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_common_buf_t com_info = {0, };
	hb_mem_graphic_buf_group_t graph_buf_group = {0, };
	hb_mem_graphic_buf_group_t info = {0, };
	int32_t planes, i;
	size_t luma_size, chroma_size, total_size;
	uint64_t virt_addr;
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	// test before open
	virt_addr = 0;
	ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr(virt_addr, &info), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr(virt_addr, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr(virt_addr, &info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr(virt_addr, &info), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test output informations
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			w[i] = 1280;
			h[i] = 720;
			format[i] = MEM_PIX_FMT_NV12;
			flags[i] = HB_MEM_USAGE_CPU_READ_NEVER;
			stride[i] = 0;
			vstride[i] = 0;
		}
	}
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr((int64_t)graph_buf_group.graph_group[0].virt_addr[0], &info), 0);
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			ASSERT_EQ(get_ycbcr_info(w[i], h[i], format[i], stride[i], vstride[i], &planes,
				&luma_size, &chroma_size, &total_size), 0);
			ASSERT_EQ(graph_buf_group.graph_group[i].plane_cnt, planes);
			ASSERT_EQ(graph_buf_group.graph_group[i].format, format[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].width, w[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].height, h[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].stride, stride[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].vstride, vstride[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].stride, stride[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].flags, flags[i]);
			for (int j = 0; j < graph_buf_group.graph_group[i].plane_cnt; j++) {
				ASSERT_GE(graph_buf_group.graph_group[i].fd[j], 0);
				ASSERT_GE(graph_buf_group.graph_group[i].share_id[j], 0);
				ASSERT_EQ(graph_buf_group.graph_group[i].size[j], (j == 0) ? luma_size : chroma_size);
				ASSERT_GT(graph_buf_group.graph_group[i].virt_addr[j], (uint8_t *)0);
				ASSERT_GT(graph_buf_group.graph_group[i].phys_addr[j], 0ULL);
			}
			for (int j = 0; j < graph_buf_group.graph_group[i].plane_cnt; j++) {
				ASSERT_EQ(hb_mem_get_graph_buf_with_vaddr((int64_t)graph_buf_group.graph_group[i].virt_addr[j], &graph_buf), 0);
				compare_get_graphic_buf(&graph_buf_group.graph_group[i], &graph_buf, graph_buf_group.graph_group[i].plane_cnt);
				ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((int64_t)graph_buf_group.graph_group[i].virt_addr[0], &com_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
				ASSERT_EQ(do_sys_command(flags[i] & HB_MEM_USAGE_PRIV_MASK), 0);
			}
		}
	}
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((int64_t)graph_buf_group.graph_group[0].virt_addr[0]), 0);

	// test output informations
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr((int64_t)graph_buf_group.graph_group[0].virt_addr[0], &info), 0);
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			ASSERT_EQ(get_ycbcr_info(w[i], h[i], format[i], stride[i], vstride[i], &planes,
				&luma_size, &chroma_size, &total_size), 0);
			ASSERT_EQ(graph_buf_group.graph_group[i].plane_cnt, planes);
			ASSERT_EQ(graph_buf_group.graph_group[i].format, format[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].width, w[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].height, h[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].stride, stride[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].vstride, vstride[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].stride, stride[i]);
			ASSERT_EQ(graph_buf_group.graph_group[i].flags, flags[i]);
			for (int j = 0; j < graph_buf_group.graph_group[i].plane_cnt; j++) {
				ASSERT_GE(graph_buf_group.graph_group[i].fd[j], 0);
				ASSERT_GE(graph_buf_group.graph_group[i].share_id[j], 0);
				ASSERT_EQ(graph_buf_group.graph_group[i].size[j], (j == 0) ? luma_size : chroma_size);
				ASSERT_GT(graph_buf_group.graph_group[i].virt_addr[j], (uint8_t *)0);
				ASSERT_GT(graph_buf_group.graph_group[i].phys_addr[j], 0ULL);
			}
			for (int j = 0; j < graph_buf_group.graph_group[i].plane_cnt; j++) {
				ASSERT_EQ(hb_mem_get_graph_buf_with_vaddr((int64_t)graph_buf_group.graph_group[i].virt_addr[j], &graph_buf), 0);
				compare_get_graphic_buf(&graph_buf_group.graph_group[i], &graph_buf, graph_buf_group.graph_group[i].plane_cnt);
				ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((int64_t)graph_buf_group.graph_group[i].virt_addr[0], &com_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
				ASSERT_EQ(do_sys_command(flags[i] & HB_MEM_USAGE_PRIV_MASK), 0);
			}
		}
	}
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((int64_t)graph_buf_group.graph_group[0].virt_addr[0]), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test open module again
	printf("%s Open module again.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr((int64_t)graph_buf_group.graph_group[0].virt_addr[0], &info), HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr((int64_t)graph_buf_group.graph_group[0].virt_addr[0], &info), HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_inc_graph_buf_group_consume_cnt_invalid_parameter) {
	hb_mem_graphic_buf_group_t in_buf = {0, };
	hb_mem_graphic_buf_group_t out_buf = {0, };
	hb_mem_graphic_buf_group_t tmp_buf = {0, };
	int32_t i, j;
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	// test before open
	ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	// test invalid informations
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			w[i] = 1280;
			h[i] = 720;
			format[i] = MEM_PIX_FMT_NV12;
			flags[i] = HB_MEM_USAGE_CPU_READ_NEVER;
			stride[i] = 0;
			vstride[i] = 0;
		}
	}
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &in_buf, bitmap),
		(int32_t)0);

	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_import_graph_buf_group(&in_buf, &out_buf), (int32_t)0);

	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1U << i)) {
			tmp_buf = in_buf;
			tmp_buf.graph_group[i].share_id[0] = 0;
			for (j = 0; j < in_buf.graph_group[i].plane_cnt; j++) {
				ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&tmp_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
			}
			tmp_buf = in_buf;
			tmp_buf.graph_group[i].size[0] = 0;
			for (j = 0; j < in_buf.graph_group[i].plane_cnt; j++) {
				ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&tmp_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
			}
			tmp_buf = in_buf;
			tmp_buf.graph_group[i].phys_addr[0] = 0;
			for (j = 0; j < in_buf.graph_group[i].plane_cnt; j++) {
				ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&tmp_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
			}
		}
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test invalid informations
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			w[i] = 1280;
			h[i] = 720;
			format[i] = MEM_PIX_FMT_NV12;
			flags[i] = HB_MEM_USAGE_CPU_READ_NEVER;
			stride[i] = 0;
			vstride[i] = 0;
		}
	}
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &in_buf, bitmap),
		(int32_t)0);

	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_import_graph_buf_group(&in_buf, &out_buf), (int32_t)0);

	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			tmp_buf = in_buf;
			tmp_buf.graph_group[i].share_id[0] = 0;
			for (j = 0; j < in_buf.graph_group[i].plane_cnt; j++) {
				ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&tmp_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
			}
			tmp_buf = in_buf;
			tmp_buf.graph_group[i].size[0] = 0;
			for (j = 0; j < in_buf.graph_group[i].plane_cnt; j++) {
				ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&tmp_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
			}
			tmp_buf = in_buf;
			tmp_buf.graph_group[i].phys_addr[0] = 0;
			for (j = 0; j < in_buf.graph_group[i].plane_cnt; j++) {
				ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&tmp_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
			}
		}
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_inc_graph_buf_group_consume_cnt_internal_thread) {
	hb_mem_graphic_buf_group_t in_buf = {0, };
	hb_mem_graphic_buf_group_t out_buf = {0, };
	hb_mem_graphic_buf_group_t in_info = {0, };
	hb_mem_graphic_buf_group_t out_info = {0, };
	int32_t i;
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	//1. first module open
	printf("%s [%d:%d] Start test case 1.\n", TAG, getpid(), getppid());
	ASSERT_EQ(hb_mem_module_open(), 0);
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			w[i] = 1280;
			h[i] = 720;
			format[i] = MEM_PIX_FMT_NV12;
			flags[i] = HB_MEM_USAGE_CPU_READ_NEVER;
			stride[i] = 0;
			vstride[i] = 0;
		}
	}
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &in_buf, bitmap),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(in_buf.graph_group[0].fd[0], &in_info), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	//1.1 test after alloc
	ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&in_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(in_buf.graph_group[0].fd[0]), (int32_t)0);

	//1.2 test after import
	ASSERT_EQ(hb_mem_import_graph_buf_group(&in_buf, &out_buf), (int32_t)0);
	compare_import_graphic_buf_group(&in_buf, &out_buf);
	ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.graph_group[0].fd[0]), (int32_t)0);

	//1.3 test after free previous buffer
	ASSERT_EQ(hb_mem_free_buf(in_buf.graph_group[0].fd[0]), 0);
	//ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_get_graph_buf_group(out_buf.graph_group[0].fd[0], &out_info), (int32_t)0);
	compare_get_graphic_buf_group(&out_buf, &out_info);
	ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.graph_group[0].fd[0]), (int32_t)0);

	//1.4 test after free import buffer
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.graph_group[0].fd[0]), 0);
	ASSERT_NE(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&out_buf), (int32_t)HB_MEM_ERR_INVALID_FD);

	//1.5 test after module close
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//2. test open module again
	printf("%s [%d:%ld] Start test case 3.\n", TAG, getpid(), gettid());
	ASSERT_EQ(hb_mem_module_open(), 0);
	//2.1 test after module reopen
	ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&out_buf), (int32_t)HB_MEM_ERR_INVALID_FD);

	//2.2 test after alloc com buf
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &in_buf, bitmap),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(in_buf.graph_group[0].fd[0], &in_info), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&in_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(in_buf.graph_group[0].fd[0]), (int32_t)0);

	//2.3 test after import buffer
	ASSERT_EQ(hb_mem_import_graph_buf_group(&in_buf, &out_buf), (int32_t)0);
	compare_import_graphic_buf_group(&in_buf, &out_buf);
	ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.graph_group[0].fd[0]), (int32_t)0);

	//2.4 test after free previous buffer
	ASSERT_EQ(hb_mem_free_buf(in_buf.graph_group[0].fd[0]), 0);
	//ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_get_graph_buf_group(out_buf.graph_group[0].fd[0], &out_info), (int32_t)0);
	compare_get_graphic_buf_group(&out_buf, &out_info);
	ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.graph_group[0].fd[0]), (int32_t)0);

	//2.5 test after free import buffer
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.graph_group[0].fd[0]), 0);
	ASSERT_NE(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&out_buf), (int32_t)HB_MEM_ERR_INVALID_FD);

	//2.6 test after close
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&in_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_get_buf_and_type_with_vaddr) {
	int32_t w_g = 1280, h_g = 720, format_g = MEM_PIX_FMT_NV12, stride_g = 0, vstride_g = 0;
	int64_t flags_g = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 4k
	uint64_t virt_addr, total_size;
	int32_t i, m;
	hb_mem_buffer_type_t type;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_group_t graph_group = {0, };
	hb_mem_common_buf_t com_info = {0, };
	hb_mem_graphic_buf_t graph_info = {0, };
	hb_mem_graphic_buf_group_t graph_group_info = {0, };
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	// test before open
	virt_addr = 0ULL;
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr(virt_addr, &type, &com_info, &graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1ULL;
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr(virt_addr, NULL, &com_info, &graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr(virt_addr, &type, NULL, &graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr(virt_addr, &type, &com_info, NULL, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr(virt_addr, &type, &com_info, &graph_info, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr(virt_addr, &type, &com_info, &graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr(virt_addr, &type, &com_info, &graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			w[m] = 1280;
			h[m] = 720;
			format[m] = MEM_PIX_FMT_NV12;
			flags[m] = HB_MEM_USAGE_CPU_READ_NEVER;
			stride[m] = 0;
			vstride[m] = 0;
		}
	}

	// test uncontiguous graph informations
	ASSERT_EQ(hb_mem_alloc_graph_buf(w_g, h_g, format_g, flags_g, stride_g, vstride_g, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags_g & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		compare_get_graphic_buf(&graph_buf, &graph_info, graph_buf.plane_cnt);

		ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		compare_get_graphic_buf(&graph_buf, &graph_info, graph_buf.plane_cnt);

		ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] + 1, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		compare_get_graphic_buf(&graph_buf, &graph_info, graph_buf.plane_cnt);

		ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] - 1, &type, &com_info,
						&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
		ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] + graph_buf.size[i], &type,
					&com_info, &graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags_g & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[0], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test contiguous graph informations
	flags_g = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w_g, h_g, format_g, flags_g, stride_g, vstride_g, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags_g & HB_MEM_USAGE_PRIV_MASK), 0);
	total_size = graph_buf.size[0] + graph_buf.size[1] + graph_buf.size[2];
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		compare_get_graphic_buf(&graph_buf, &graph_info, graph_buf.plane_cnt);

		ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		compare_get_graphic_buf(&graph_buf, &graph_info, graph_buf.plane_cnt);

		ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] + 1, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		compare_get_graphic_buf(&graph_buf, &graph_info, graph_buf.plane_cnt);

		ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] + total_size, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags_g & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[0], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test common informations
	flags_g = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags_g, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags_g & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)0);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);
	compare_get_common_buf(&com_buf, &com_info);

	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)0);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);
	compare_get_common_buf(&com_buf, &com_info);

	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr + 1, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)0);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);
	compare_get_common_buf(&com_buf, &com_info);

	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr - 1, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr + com_buf.size, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags_g & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	//test for uncontiguous graphic buffer group
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_group, bitmap),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			for (i = 0; i < graph_group.graph_group[m].plane_cnt; i++) {
				ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)0);
				ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC_GROUP);
				compare_get_graphic_buf_group(&graph_group, &graph_group_info);

				ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i], &type, &com_info,
									&graph_info, &graph_group_info), (int32_t)0);
				ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC_GROUP);
				compare_get_graphic_buf_group(&graph_group, &graph_group_info);

				ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i] + 1, &type, &com_info,
									&graph_info, &graph_group_info), (int32_t)0);
				ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC_GROUP);
				compare_get_graphic_buf_group(&graph_group, &graph_group_info);

				ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i] - 1, &type, &com_info,
								&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
				ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i] + graph_buf.size[i], &type,
							&com_info, &graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
			}
		}
	}
	ASSERT_EQ(hb_mem_free_buf(graph_group.graph_group[0].fd[0]), 0);
	ASSERT_NE(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[0].virt_addr[0], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	//test for contiguous graphic buffer group
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_group, bitmap),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			for (i = 0; i < graph_group.graph_group[m].plane_cnt; i++) {
				ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i], &type, &com_info,
									&graph_info, &graph_group_info), (int32_t)0);
				ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC_GROUP);
				compare_get_graphic_buf_group(&graph_group, &graph_group_info);

				ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i], &type, &com_info,
									&graph_info, &graph_group_info), (int32_t)0);
				ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC_GROUP);
				compare_get_graphic_buf_group(&graph_group, &graph_group_info);

				ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i] + 1, &type, &com_info,
									&graph_info, &graph_group_info), (int32_t)0);
				ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC_GROUP);
				compare_get_graphic_buf_group(&graph_group, &graph_group_info);

				/* ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i] + total_size, &type, &com_info,
									&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR); */
			}
		}
	}
	ASSERT_EQ(hb_mem_free_buf(graph_group.graph_group[0].fd[0]), 0);
	ASSERT_NE(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[0].virt_addr[0], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[0], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[0].virt_addr, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[0], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[0].virt_addr, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr(virt_addr, &type, &com_info, &graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			w[m] = 1280;
			h[m] = 720;
			format[m] = MEM_PIX_FMT_NV12;
			flags[m] = HB_MEM_USAGE_CPU_READ_NEVER;
			stride[m] = 0;
			vstride[m] = 0;
		}
	}

	// test uncontiguous graph informations
	ASSERT_EQ(hb_mem_alloc_graph_buf(w_g, h_g, format_g, flags_g, stride_g, vstride_g, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags_g & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		compare_get_graphic_buf(&graph_buf, &graph_info, graph_buf.plane_cnt);

		ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		compare_get_graphic_buf(&graph_buf, &graph_info, graph_buf.plane_cnt);

		ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] + 1, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		compare_get_graphic_buf(&graph_buf, &graph_info, graph_buf.plane_cnt);

		ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] - 1, &type, &com_info,
						&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
		ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] + graph_buf.size[i], &type,
					&com_info, &graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags_g & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[0], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test contiguous graph informations
	flags_g = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w_g, h_g, format_g, flags_g, stride_g, vstride_g, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags_g & HB_MEM_USAGE_PRIV_MASK), 0);
	total_size = graph_buf.size[0] + graph_buf.size[1] + graph_buf.size[2];
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		compare_get_graphic_buf(&graph_buf, &graph_info, graph_buf.plane_cnt);

		ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		compare_get_graphic_buf(&graph_buf, &graph_info, graph_buf.plane_cnt);

		ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] + 1, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		compare_get_graphic_buf(&graph_buf, &graph_info, graph_buf.plane_cnt);

		ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] + total_size, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags_g & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[0], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test common informations
	flags_g = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags_g, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags_g & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)0);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);
	compare_get_common_buf(&com_buf, &com_info);

	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)0);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);
	compare_get_common_buf(&com_buf, &com_info);

	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr + 1, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)0);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);
	compare_get_common_buf(&com_buf, &com_info);

	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr - 1, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr + com_buf.size, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags_g & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	//test for uncontiguous graphic buffer group
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_group, bitmap),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			for (i = 0; i < graph_group.graph_group[m].plane_cnt; i++) {
				ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)0);
				ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC_GROUP);
				compare_get_graphic_buf_group(&graph_group, &graph_group_info);

				ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i], &type, &com_info,
									&graph_info, &graph_group_info), (int32_t)0);
				ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC_GROUP);
				compare_get_graphic_buf_group(&graph_group, &graph_group_info);

				ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i] + 1, &type, &com_info,
									&graph_info, &graph_group_info), (int32_t)0);
				ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC_GROUP);
				compare_get_graphic_buf_group(&graph_group, &graph_group_info);

				ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i] - 1, &type, &com_info,
								&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
				ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i] + graph_buf.size[i], &type,
							&com_info, &graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
			}
		}
	}
	ASSERT_EQ(hb_mem_free_buf(graph_group.graph_group[0].fd[0]), 0);
	ASSERT_NE(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[0].virt_addr[0], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	//test for contiguous graphic buffer group
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_group, bitmap),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			for (i = 0; i < graph_group.graph_group[m].plane_cnt; i++) {
				ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i], &type, &com_info,
									&graph_info, &graph_group_info), (int32_t)0);
				ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC_GROUP);
				compare_get_graphic_buf_group(&graph_group, &graph_group_info);

				ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i], &type, &com_info,
									&graph_info, &graph_group_info), (int32_t)0);
				ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC_GROUP);
				compare_get_graphic_buf_group(&graph_group, &graph_group_info);

				ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i] + 1, &type, &com_info,
									&graph_info, &graph_group_info), (int32_t)0);
				ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC_GROUP);
				compare_get_graphic_buf_group(&graph_group, &graph_group_info);

				/* ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i] + total_size, &type, &com_info,
									&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR); */
			}
		}
	}
	ASSERT_EQ(hb_mem_free_buf(graph_group.graph_group[0].fd[0]), 0);
	ASSERT_NE(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[0].virt_addr[0], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[0], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[0].virt_addr, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_module_close(), 0);

	// test after close
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[0], &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	ASSERT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_group.graph_group[0].virt_addr, &type, &com_info,
							&graph_info, &graph_group_info), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST_F(MemApiTest, test_hb_mem_inc_user_consume_cnt) {
	uint64_t size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t fd = 0;
	hb_mem_common_buf_t in_buf = {0, };

	// test before open
	fd = -1;
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(fd), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	fd = 1;
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	fd = -1;
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(fd), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(fd), (int32_t)HB_MEM_ERR_INVALID_FD);
	fd = 1;
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(fd), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test invalid informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	fd = -1;
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(fd), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(fd), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(in_buf.fd + 1), (int32_t)HB_MEM_ERR_INVALID_FD);

	//normal inc
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(in_buf.fd), (int32_t)0);
	//double inc
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(in_buf.fd), (int32_t)0);

	//inc after dec
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(in_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(in_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(in_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(in_buf.fd), (int32_t)0);

	//inc after free
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(in_buf.fd), (int32_t)HB_MEM_ERR_INVALID_FD);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//inc after close
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(in_buf.fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(in_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_dec_user_consume_cnt) {
	uint64_t size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t fd = 0;
	hb_mem_common_buf_t in_buf = {0, };

	// test before open
	fd = -1;
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(fd), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
	fd = 1;
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	fd = -1;
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(fd), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(fd), (int32_t)HB_MEM_ERR_INVALID_FD);
	fd = 1;
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(fd), (int32_t)HB_MEM_ERR_INVALID_FD);

	// test invalid informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	fd = -1;
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(fd), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	fd = 0;
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(fd), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(in_buf.fd + 1), (int32_t)HB_MEM_ERR_INVALID_FD);

	//normal dec
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(in_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(in_buf.fd), (int32_t)0);

	//double inc
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(in_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(in_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(in_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(in_buf.fd), (int32_t)0);

	//inc after dec
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(in_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(in_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(in_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(in_buf.fd), (int32_t)0);

	//dec after free
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(in_buf.fd), (int32_t)HB_MEM_ERR_INVALID_FD);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//inc after close
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(in_buf.fd), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//dec before inc
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(in_buf.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(in_buf.fd), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_module_close(), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(in_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(in_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_inc_user_consume_cnt_with_vaddr) {
	uint64_t size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t virt_addr = 0;
	hb_mem_common_buf_t in_buf = {0, };

	// test before open
	virt_addr = 0;
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr(virt_addr), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr(virt_addr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	virt_addr = 0;
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr(virt_addr), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr(virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test invalid informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	virt_addr = 0;
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr(virt_addr), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr(virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr - 1UL), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	//normal inc
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);
	//double inc
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);

	//inc after dec
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);

	//inc after free
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//inc after close
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_dec_user_consume_cnt_with_vaddr) {
	uint64_t size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t virt_addr = 0;
	hb_mem_common_buf_t in_buf = {0, };

	// test before open
	virt_addr = 0;
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr(virt_addr), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr(virt_addr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//test after open
	ASSERT_EQ(hb_mem_module_open(), 0);
	virt_addr = 0;
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr(virt_addr), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr(virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	// test invalid informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	virt_addr = 0;
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr(virt_addr), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	virt_addr = 1;
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr(virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr - 1UL), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	//normal dec
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);

	//double inc
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);

	//inc after dec
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);

	//dec after free
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//inc after close
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	//dec before inc
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_module_close(), 0);

	//test reopen
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)in_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemApiTest, test_hb_mem_import_com_buf_with_paddr) {
	uint64_t size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;;
	uint64_t paddr = 0;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	uint8_t tmp = 0x55;
	int32_t i = 0;

	// test before open
	paddr = 0;
	ASSERT_EQ(hb_mem_import_com_buf_with_paddr(paddr, size, flags, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	paddr = 1;
	size = 0;
	ASSERT_EQ(hb_mem_import_com_buf_with_paddr(paddr, size, flags, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	size = 1024 * 64;
	ASSERT_EQ(hb_mem_import_com_buf_with_paddr(paddr, size, flags, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	ASSERT_EQ(hb_mem_import_com_buf_with_paddr(paddr, size, flags, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf), (int32_t)0);
	out_buf.virt_addr[0] = tmp;
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf.virt_addr), 0);

	paddr = com_buf.phys_addr - 1;
	ASSERT_EQ(hb_mem_import_com_buf_with_paddr(paddr, size, flags, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	paddr = com_buf.phys_addr + 1;
	ASSERT_EQ(hb_mem_import_com_buf_with_paddr(paddr, size, flags, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	paddr = com_buf.phys_addr;

	ASSERT_EQ(hb_mem_import_com_buf_with_paddr(paddr, size - 1, flags, &out_buf), (int32_t)0);
	for (i = 0; (uint64_t)i < size - 1; i++) {
		out_buf.virt_addr[i] = tmp;
	}
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf.virt_addr), 0);

	ASSERT_EQ(hb_mem_import_com_buf_with_paddr(paddr, size + 1, flags, &out_buf), (int32_t)0);
	for (i = 0; (uint64_t)i < size + 1; i++) {
		out_buf.virt_addr[i] = tmp;
	}
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf.virt_addr), 0);

	size = 1024 * 1024 * 64;
	ASSERT_EQ(hb_mem_import_com_buf_with_paddr(paddr, size, flags, &out_buf), (int32_t)0);
	for (i = 0; (uint64_t)i < size; i++) {
		out_buf.virt_addr[i] = tmp;
	}
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf.virt_addr), 0);

	size = 1024 * 1024 * 4;
	ASSERT_EQ(hb_mem_import_com_buf_with_paddr(paddr, size, flags, &out_buf), (int32_t)0);
	for (i = 0; (uint64_t)i < size; i++) {
		out_buf.virt_addr[i] = tmp;
	}
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf.virt_addr), 0);

	paddr = 0x80000000;
	ASSERT_EQ(hb_mem_import_com_buf_with_paddr(paddr, size, flags, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	size = 1024 * 64;
	paddr = 0x2a2e0000;
	ASSERT_EQ(hb_mem_import_com_buf_with_paddr(paddr, size, flags, &out_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemApiTest, test_hb_mem_dma_copy) {
	int32_t w = 1920, h = 1080;
	int32_t format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 1024 * 4;
	int32_t i = 0;
	hbmem_addr_t dst_vaddr, src_vaddr;
	hb_mem_common_buf_t src_com_buf = {0, };
	hb_mem_graphic_buf_t src_graph_buf = {0, };
	hb_mem_common_buf_t dst_com_buf = {0, };
	hb_mem_graphic_buf_t dst_graph_buf = {0, };

	dst_vaddr = 0;
	src_vaddr = 0;
	ASSERT_EQ(hb_mem_dma_copy(dst_vaddr, src_vaddr, size), HB_MEM_ERR_INVALID_PARAMS);
	dst_vaddr = 0;
	src_vaddr = 1;
	ASSERT_EQ(hb_mem_dma_copy(dst_vaddr, src_vaddr, size), HB_MEM_ERR_INVALID_PARAMS);
	dst_vaddr = 1;
	src_vaddr = 0;
	ASSERT_EQ(hb_mem_dma_copy(dst_vaddr, src_vaddr, size), HB_MEM_ERR_INVALID_PARAMS);
	dst_vaddr = 1;
	src_vaddr = 1;
	size = 0;
	ASSERT_EQ(hb_mem_dma_copy(dst_vaddr, src_vaddr, size), HB_MEM_ERR_INVALID_PARAMS);
	dst_vaddr = 1;
	src_vaddr = 1;
	size = 1;
	ASSERT_EQ(hb_mem_dma_copy(dst_vaddr, src_vaddr, size), HB_MEM_ERR_MODULE_NOT_FOUND);

	ASSERT_EQ(hb_mem_module_open(), 0);

	size = 1024 * 1024 * 4;
	ASSERT_EQ(hb_mem_dma_copy(dst_vaddr, src_vaddr, size), HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &src_com_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &dst_com_buf), (int32_t)0);

	ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_com_buf.virt_addr, (uint64_t)src_com_buf.virt_addr, size), 0);
	ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_com_buf.virt_addr, (uint64_t)src_com_buf.virt_addr, size / 2U), 0);
	ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_com_buf.virt_addr + 1, (uint64_t)src_com_buf.virt_addr, size - 1), 0);
	ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_com_buf.virt_addr, (uint64_t)src_com_buf.virt_addr + 1, size - 1), 0);

	ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_com_buf.virt_addr + 1, (uint64_t)src_com_buf.virt_addr, size), HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_com_buf.virt_addr, (uint64_t)src_com_buf.virt_addr + 1, size), HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_com_buf.virt_addr, (uint64_t)src_com_buf.virt_addr, size + 1), HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_com_buf.virt_addr - 1, (uint64_t)src_com_buf.virt_addr, size), HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_com_buf.virt_addr, (uint64_t)src_com_buf.virt_addr - 1, size), HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &src_graph_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &dst_graph_buf),
		(int32_t)0);

	ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_graph_buf.virt_addr[0] - 1, (uint64_t)src_graph_buf.virt_addr[0], src_graph_buf.size[0]), HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_graph_buf.virt_addr[0], (uint64_t)src_graph_buf.virt_addr[0] - 1, src_graph_buf.size[0]), HB_MEM_ERR_INVALID_VADDR);
	for (i = 0; i < src_graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_graph_buf.virt_addr[i], (uint64_t)src_graph_buf.virt_addr[i], src_graph_buf.size[i]), 0);
		ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_graph_buf.virt_addr[i], (uint64_t)src_graph_buf.virt_addr[i], src_graph_buf.size[i] / 2), 0);
		ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_graph_buf.virt_addr[i] + 1, (uint64_t)src_graph_buf.virt_addr[i], src_graph_buf.size[i] - 1), 0);
		ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_graph_buf.virt_addr[i], (uint64_t)src_graph_buf.virt_addr[i] + 1, src_graph_buf.size[i] - 1), 0);

		ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_graph_buf.virt_addr[i], (uint64_t)src_graph_buf.virt_addr[i], src_graph_buf.size[i] + 1), HB_MEM_ERR_INVALID_VADDR);
	}
	ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_graph_buf.virt_addr[i - 1] + 1, (uint64_t)src_graph_buf.virt_addr[i - 1], src_graph_buf.size[i - 1]),
		HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_graph_buf.virt_addr[i - 1], (uint64_t)src_graph_buf.virt_addr[i - 1] + 1, src_graph_buf.size[i - 1]),
		HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_com_buf.virt_addr - 1, (uint64_t)src_graph_buf.virt_addr[0], src_graph_buf.size[0]), HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_com_buf.virt_addr, (uint64_t)src_graph_buf.virt_addr[0] - 1, src_graph_buf.size[0]), HB_MEM_ERR_INVALID_VADDR);
	for (i = 0; i < src_graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_com_buf.virt_addr, (uint64_t)src_graph_buf.virt_addr[i], src_graph_buf.size[i]), 0);
		ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_com_buf.virt_addr, (uint64_t)src_graph_buf.virt_addr[i], src_graph_buf.size[i] / 2), 0);
		ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_com_buf.virt_addr + 1, (uint64_t)src_graph_buf.virt_addr[i], src_graph_buf.size[i] - 1), 0);
		ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_com_buf.virt_addr, (uint64_t)src_graph_buf.virt_addr[i] + 1, src_graph_buf.size[i] - 1), 0);

		ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_com_buf.virt_addr, (uint64_t)src_graph_buf.virt_addr[i], src_graph_buf.size[i] + 1), HB_MEM_ERR_INVALID_VADDR);
	}
	ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_com_buf.virt_addr, (uint64_t)src_graph_buf.virt_addr[i - 1] + 1, src_graph_buf.size[i - 1]),
		HB_MEM_ERR_INVALID_VADDR);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_EQ(hb_mem_dma_copy((uint64_t)dst_com_buf.virt_addr, (uint64_t)src_com_buf.virt_addr, size), HB_MEM_ERR_MODULE_NOT_FOUND);
}

}  // namespace test
}  // namespace memAllocator
