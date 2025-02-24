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

#define TAG "[MemFunctionTest]"

#define QUEUE_ITEM_CNT 5
#define BACKEND_TYPE_RAW(backend)	(((uint64_t)backend >> 24) & 0xFFu)
#define ENV_HBMEM_CACHEABLE "HBMEM_CACHEABLE"

using namespace ::testing;

namespace memFunction {
namespace test {

typedef struct MemShareTestContext {
	int32_t quit;
	int32_t buf_imported;
	int32_t buf_freed;
	int32_t share_client;
	hb_mem_common_buf_t com_buf;
	hb_mem_graphic_buf_t graph_buf;
	hb_mem_pool_t pool;
	hb_mem_share_pool_t share_pool;
	hb_mem_graphic_buf_group_t graph_group;
} MemShareTestContext;

typedef struct MemQueueTestContext {
	int32_t quit;
	hb_mem_buf_queue_t share_queue;
} MemQueueTestContext;

typedef struct MemFunctionTestContext {
} MemFunctionTestContext;

class MemFunctionTest:public testing::Test {
protected:
static void SetUpTestCase() {
    std::cout<<"Setup MemFunctionTest test case"<<std::endl;
}

static void TearDownTestCase() {
    std::cout<<"Tear down MemFunctionTest test case"<<std::endl;
}

virtual void SetUp() {
}

virtual void TearDown()
{
}

public:
	int32_t idx;

};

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

/*********************************************************************************************************************
***********************************************  interface function test  ********************************************
**********************************************************************************************************************/
TEST_F(MemFunctionTest, test_hbmem_version_function) {
	uint32_t major, minor, patch;

	ASSERT_EQ(hbmem_version(&major, &minor, &patch), 0);
	printf("%s Get version %d.%d.%d.\n", TAG, major, minor, patch);
	ASSERT_EQ(major, (uint32_t)USER_API_VERSION_MAJOR);
	ASSERT_EQ(minor, (uint32_t)USER_API_VERSION_MINOR);
	ASSERT_EQ(patch, (uint32_t)USER_API_VERSION_PATCH);
}

TEST_F(MemFunctionTest, test_hbmem_alloc_function) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * test_lable = "horizon";
	const char * lable = NULL;
	hbmem_addr_t vaddr;
	uint8_t *tmp_vaddr;

	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *) vaddr;
	tmp_vaddr[0] = 55;
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	flags = BACKEND_TYPE(BACKEND_ION_CARVEOUT);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *) vaddr;
	tmp_vaddr[0] = 55;
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

#ifdef HOBOT_J6P
	flags = BACKEND_TYPE(BACKEND_ION_SRAM);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *) vaddr;
	tmp_vaddr[0] = 55;
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
#endif

	flags = BACKEND_TYPE(BACKEND_ION_CARVEOUT) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *) vaddr;
	tmp_vaddr[0] = 55;
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, test_lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *) vaddr;
	tmp_vaddr[0] = 55;
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

#ifdef HOBOT_J6P
	flags = BACKEND_TYPE(BACKEND_ION_SRAM) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, test_lable);
	ASSERT_NE(vaddr, 0ULL);
	tmp_vaddr = (uint8_t *) vaddr;
	tmp_vaddr[0] = 55;
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
#endif
}

TEST_F(MemFunctionTest, test_hbmem_free_function) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr;
	uint8_t *tmp_vaddr;

	flags = BACKEND_TYPE(BACKEND_ION_CMA);
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	tmp_vaddr = (uint8_t *) vaddr;
	tmp_vaddr[0] = 55;
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hbmem_mmap_function) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	uint64_t paddr;
	hbmem_addr_t vaddr, vaddr2;
	uint8_t *tmp_vaddr, *tmp_vaddr2;

	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	paddr = hbmem_phyaddr(vaddr);
	ASSERT_NE(paddr, 0ULL);

	vaddr2 = hbmem_mmap(paddr, size, flags);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *) vaddr2;
	tmp_vaddr[0] = 55;
	tmp_vaddr2 = (uint8_t *) vaddr;
	ASSERT_EQ(tmp_vaddr[0], tmp_vaddr2[0]);

	hbmem_munmap(vaddr2);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hbmem_mmap_with_share_id_function) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	int32_t share_id = 1;
	const char * lable = NULL;
	uint64_t paddr;
	hbmem_addr_t vaddr, vaddr2;
	uint8_t *tmp_vaddr, *tmp_vaddr2;
	hb_mem_common_buf_t com_buf = {0, };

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
	tmp_vaddr2 = (uint8_t *) vaddr;
	ASSERT_EQ(tmp_vaddr[0], tmp_vaddr2[0]);

	hbmem_munmap(vaddr2);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hbmem_munmap_function) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	uint64_t paddr;
	hbmem_addr_t vaddr, vaddr2;
	uint8_t *tmp_vaddr, *tmp_vaddr2;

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
	tmp_vaddr2 = (uint8_t *) vaddr;
	ASSERT_EQ(tmp_vaddr[0], tmp_vaddr2[0]);

	hbmem_munmap(vaddr2);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hbmem_is_cacheable_function) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr;

	// case 1
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hbmem_is_cacheable(vaddr), 1);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hbmem_cache_invalid_function) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr;

	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_cache_invalid(vaddr, size);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hbmem_cache_clean_funtion) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr;

	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	hbmem_cache_clean(vaddr, size);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	hbmem_cache_clean(vaddr, size);
}

TEST_F(MemFunctionTest, test_hbmem_phyaddr_function) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	uint64_t paddr = 0;
	hbmem_addr_t vaddr;

	// case 1
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	paddr = hbmem_phyaddr(vaddr);
	ASSERT_NE(paddr, 0ULL);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hbmem_virtaddr_function) {
	uint32_t size = 1024 * 64; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr, vaddr_out;
	uint8_t *tmp_vaddr, *tmp_vaddr2;

	// case 1
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	vaddr_out = hbmem_virtaddr(vaddr);
	ASSERT_EQ(vaddr_out, vaddr);
	tmp_vaddr = (uint8_t *) vaddr_out;
	tmp_vaddr[0] = 55;
	tmp_vaddr2 = (uint8_t *) vaddr;
	ASSERT_EQ(tmp_vaddr[0], tmp_vaddr2[0]);

	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hbmem_info_function) {
	uint32_t size = 1024 * 64, out_size; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr, start;
	uint8_t *tmp_vaddr, *tmp_vaddr2;

	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hbmem_info(vaddr, &start, &out_size), 0);
	ASSERT_EQ(vaddr, start);
	ASSERT_EQ(size, out_size);
	tmp_vaddr = (uint8_t *) start;
	tmp_vaddr[0] = 55;
	tmp_vaddr2 = (uint8_t *) vaddr;
	ASSERT_EQ(tmp_vaddr[0], tmp_vaddr2[0]);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hbmem_dmacpy_function) {
	uint32_t size = 1024 * 64, i; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t dst_vaddr, src_vaddr;
	uint8_t *tmp_vaddr;
	uint8_t value = 55;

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

	ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, size), 0);
	hbmem_cache_invalid(dst_vaddr, size);
	tmp_vaddr = (uint8_t *)dst_vaddr;
	for (i = 0; i < size; i++) {
		ASSERT_EQ(tmp_vaddr[i], value);
	}

	hbmem_free(src_vaddr);
	hbmem_free(dst_vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hbmem_get_share_id_function) {
	uint32_t size = 1024 * 64; // 8k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t vaddr;
	int32_t share_id = -1;

	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hbmem_get_share_id(vaddr, &share_id), 0);
	ASSERT_NE(share_id, -1);
	hbmem_free(vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_get_version_function) {
	uint32_t major, minor, patch;

	ASSERT_EQ(hb_mem_get_version(&major, &minor, &patch), 0);
	printf("%s Get version %d.%d.%d.\n", TAG, major, minor, patch);
	ASSERT_EQ(major, (uint32_t)USER_API_VERSION_MAJOR);
	ASSERT_EQ(minor, (uint32_t)USER_API_VERSION_MINOR);
	ASSERT_EQ(patch, (uint32_t)USER_API_VERSION_PATCH);
}

TEST_F(MemFunctionTest, test_hb_mem_module_open_function) {
	uint64_t size = 64 * 1024;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_GE(com_buf.fd, 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_module_close_function) {
	uint64_t size = 64 * 1024;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	// test resouce cleanup
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	printf("%s Get fd %d.\n", TAG, com_buf.fd);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	ASSERT_EQ(com_buf.fd, info.fd);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

/* TEST_F(MemFunctionTest, test_hb_mem_check_version_function) {
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_check_version(), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
} */

TEST_F(MemFunctionTest, test_hb_mem_alloc_com_buf_heap_flag_function) {
	uint64_t size = 1024 * 64, read_size = 1024, j; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };
	uint8_t tmp = 55;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test dma heap type
	size = 1024 * 64; // 64k
	flags |= HB_MEM_USAGE_PRIV_HEAP_DMA;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		com_buf.virt_addr[j] = tmp;
	}
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test carevout heap type
	size = 1024 * 64; // 64k
	flags |= HB_MEM_USAGE_PRIV_HEAP_RESERVED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		com_buf.virt_addr[j] = tmp;
	}
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	// test sram heap type
#ifdef HOBOT_J6P
	size = 1024 * 64; // 64k
	flags |= HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++)
		com_buf.virt_addr[j] = tmp;
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
#endif

	// test carevout 2 heap type
	size = 1024 * 64; // 64k
	flags |= HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		com_buf.virt_addr[j] = tmp;
	}
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	// test default heap type
	size = 1024 * 64; // 64k
	flags |= HB_MEM_USAGE_PRIV_MASK;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		com_buf.virt_addr[j] = tmp;
	}
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_alloc_com_buf_initialized_flag_function) {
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
}

TEST_F(MemFunctionTest, test_hb_mem_alloc_com_buf_cache_flag_function) {
	uint64_t i, size = 1024 * 64, read_size = 1024, j; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };
	uint8_t tmp = 55;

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
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		for (j = 0; j < read_size; j++) {
			com_buf.virt_addr[j] = tmp;
		}
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

		// test cached mem, we should do this with some hardware ip
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED; // cached memory
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		for (j = 0; j < read_size; j++) {
			com_buf.virt_addr[j] = tmp;
		}
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_alloc_com_buf_read_write_flag_function) {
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
}

TEST_F(MemFunctionTest, test_hb_mem_alloc_com_buf_hw_flag_function) {
	uint64_t i, j;
	uint64_t size = 1024 * 64, read_size = 1024; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };
	uint8_t tmp = 55;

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
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
			ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
			if (com_buf.virt_addr == NULL) {
				return;
			}
			for (j = 0; j < read_size; j++) {
				com_buf.virt_addr[j] = tmp;
			}
			ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		}
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_get_com_buf_function) {
	uint64_t size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test output informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	ASSERT_EQ(com_buf.fd, info.fd);
	ASSERT_GT(com_buf.share_id, 0);
	ASSERT_EQ(com_buf.flags, info.flags);
	ASSERT_EQ(com_buf.size, info.size);
	ASSERT_EQ(com_buf.virt_addr, info.virt_addr);
	ASSERT_EQ(com_buf.phys_addr, info.phys_addr);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_alloc_graph_buf_heap_flag_function) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	uint64_t read_size = 1024, j;
	uint8_t tmp = 55;

	// open module
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test DMA heap type
	flags |= HB_MEM_USAGE_PRIV_HEAP_DMA;
	printf("%s Allocate from dma.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		graph_buf.virt_addr[0][j] = tmp;
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

	// test Carveout heap type
	flags |= HB_MEM_USAGE_PRIV_HEAP_RESERVED;
	printf("%s Allocate from reserved.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		graph_buf.virt_addr[0][j] = tmp;
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

	// test heap type
#ifdef HOBOT_J6P
	flags |= HB_MEM_USAGE_PRIV_HEAP_SRAM;
	printf("%s Allocate from sram.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++)
		graph_buf.virt_addr[0][j] = tmp;
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
#endif

	// test heap type
	flags |= HB_MEM_USAGE_PRIV_MASK;
	printf("%s Allocate from none.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		graph_buf.virt_addr[0][j] = tmp;
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_alloc_graph_buf_initialized_flag_function) {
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
}

TEST_F(MemFunctionTest, test_hb_mem_alloc_graph_buf_cache_flag_function) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	uint64_t i;
	uint64_t read_size = 1024, j;
	uint8_t tmp = 55;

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
		ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
		if (graph_buf.virt_addr[0] == NULL) {
			return;
		}
		for (j = 0; j < read_size; j++) {
			graph_buf.virt_addr[0][j] = tmp;
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

		// test uncached, we should do this with some hardware ip
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN; // uncached memory
		printf("%s Allocate with uncached flag.\n", TAG);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
		if (graph_buf.virt_addr[0] == NULL) {
			return;
		}
		for (j = 0; j < read_size; j++) {
			graph_buf.virt_addr[0][j] = tmp;
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_alloc_graph_buf_read_write_flag_function) {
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
}

TEST_F(MemFunctionTest, test_hb_mem_alloc_graph_buf_hw_flag_function) {
	uint64_t i, j;
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	uint64_t read_size = 1024, k;
	uint8_t tmp = 55;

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
			ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
			if (graph_buf.virt_addr[0] == NULL) {
				return;
			}
			for (k = 0; k < read_size; k++) {
				graph_buf.virt_addr[0][k] = tmp;
			}
			ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		}
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_alloc_graph_com_buf_format_function) {
	int32_t w = 1920, h = 1080, stride = 0, vstride = 0;
	int32_t input_format;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	int32_t planes;
	size_t luma_size, chroma_size, total_size, size;
	uint64_t read_size = 1024, i;
	uint8_t tmp = 55;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test yuv format
	flags |= HB_MEM_USAGE_PRIV_HEAP_DMA;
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
		ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
		if (graph_buf.virt_addr[0] == NULL) {
			return;
		}
		for (i = 0; i < read_size; i++) {
			graph_buf.virt_addr[0][i] = tmp;
		}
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
		ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
		if (graph_buf.virt_addr[0] == NULL) {
			return;
		}
		for (i = 0; i < read_size; i++) {
			graph_buf.virt_addr[0][i] = tmp;
		}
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
		ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
		if (graph_buf.virt_addr[0] == NULL) {
			return;
		}
		for (i = 0; i < read_size; i++) {
			graph_buf.virt_addr[0][i] = tmp;
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		printf("%s Get planes %d size %lu for format %d.\n",
			TAG, planes, size, input_format);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

/* TEST_F(MemFunctionTest, test_hb_mem_alloc_graph_com_buf_stride_function) {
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

TEST_F(MemFunctionTest, test_hb_mem_alloc_graph_com_buf_contiguous_flag_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	int32_t planes, i;
	size_t luma_size = 0, chroma_size = 0, total_size = 0;
	uint64_t read_size = 1024, j;
	uint8_t tmp = 55;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test yuv format
	for (format = MEM_PIX_FMT_RGB565; format <= MEM_PIX_FMT_RAW24; format++) {
		printf("%s [%d:%ld] Start Test format %d.\n", TAG, getpid(), gettid(), format);
		flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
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
		ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
		if (graph_buf.virt_addr[0] == NULL) {
			return;
		}
		for (j = 0; j < read_size; j++) {
			graph_buf.virt_addr[0][j] = tmp;
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		printf("%s Get planes %d luma size %lu, chroma size %lu for format %d stride %d vstride %d.\n",
			TAG, planes, luma_size, chroma_size, format, stride, vstride);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_get_graphic_buf_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	int32_t planes;
	size_t luma_size, chroma_size, total_size;

	ASSERT_EQ(hb_mem_module_open(), 0);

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
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_free_buf_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 4; // 4k
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t com_buf2 = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t graph_buf2 = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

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

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_invalidate_buf_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	uint64_t offset, offset_size;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	uint64_t read_size = 1024, j;
	uint8_t tmp = 55;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		graph_buf.virt_addr[0][j] = tmp;
	}
	offset_size = graph_buf.size[0];
	offset = 0;
	ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		com_buf.virt_addr[j] = tmp;
	}
	offset = 0;
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test uncached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		graph_buf.virt_addr[0][j] = tmp;
	}
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test uncached common buffer
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		com_buf.virt_addr[j] = tmp;
	}
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	//test contigous graphic buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		graph_buf.virt_addr[0][j] = tmp;
	}
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, graph_buf.size[0] + graph_buf.size[1]), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_flush_buf_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	uint64_t offset, offset_size;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	uint64_t read_size = 1024, j;
	uint8_t tmp = 55;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		graph_buf.virt_addr[0][j] = tmp;
	}
	offset_size = graph_buf.size[0];
	offset = 0;
	ASSERT_EQ(hb_mem_flush_buf(graph_buf.fd[0], offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		com_buf.virt_addr[j] = tmp;
	}
	offset_size = size;
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test uncached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		graph_buf.virt_addr[0][j] = tmp;
	}
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_flush_buf(graph_buf.fd[0], offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test uncached common buffer
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		com_buf.virt_addr[j] = tmp;
	}
	offset_size = size;
	ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	//test contigous graphic buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN  | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		graph_buf.virt_addr[0][j] = tmp;
	}
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_flush_buf(graph_buf.fd[0], offset, graph_buf.size[0] + graph_buf.size[1]), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_is_valid_buf_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	int32_t valid, i;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test uncontiguous graph informations
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i], 1, &valid), (int32_t)0);
		ASSERT_EQ(valid, (int32_t)1);
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i], graph_buf.size[i], &valid), (int32_t)0);
		ASSERT_EQ(valid, (int32_t)1);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test contiguous graph informations
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i], 1, &valid), (int32_t)0);
		ASSERT_EQ(valid, (int32_t)1);
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i], graph_buf.size[i], &valid), (int32_t)0);
		ASSERT_EQ(valid, (int32_t)1);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test common informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, 1, &valid), (int32_t)0);
	ASSERT_EQ(valid, (int32_t)1);
	ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, com_buf.size, &valid), (int32_t)0);
	ASSERT_EQ(valid, (int32_t)1);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_get_phys_addr_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	uint64_t phys_addr;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t i;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test uncontiguous graph informations
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i ++) {
		ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i], &phys_addr), (int32_t)0);
		ASSERT_EQ(phys_addr, graph_buf.phys_addr[i]);
		ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i] + graph_buf.size[i] - 1, &phys_addr), (int32_t)0);
		ASSERT_EQ(phys_addr, graph_buf.phys_addr[i] + graph_buf.size[i] - 1);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test contiguous graph informations
	flags |= HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i ++) {
		ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i], &phys_addr), (int32_t)0);
		ASSERT_EQ(phys_addr, graph_buf.phys_addr[i]);
		ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)graph_buf.virt_addr[i] + graph_buf.size[i] - 1, &phys_addr), (int32_t)0);
		ASSERT_EQ(phys_addr, graph_buf.phys_addr[i] + graph_buf.size[i] - 1);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test common informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr, &phys_addr), (int32_t)0);
	ASSERT_EQ(phys_addr, com_buf.phys_addr);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr + com_buf.size - 1, &phys_addr), (int32_t)0);
	ASSERT_EQ(phys_addr, com_buf.phys_addr + com_buf.size - 1);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_invalidate_buf_with_vaddr_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	uint64_t offset_size;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	uint64_t read_size = 1024, j;
	uint8_t tmp = 55;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		graph_buf.virt_addr[0][j] = tmp;
	}
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		com_buf.virt_addr[j] = tmp;
	}
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test uncached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		graph_buf.virt_addr[0][j] = tmp;
	}
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test uncached common buffer
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		com_buf.virt_addr[j] = tmp;
	}
	offset_size = size;
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	//test contiguous graphic buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		graph_buf.virt_addr[0][j] = tmp;
	}
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_invalidate_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], graph_buf.size[0] + graph_buf.size[1]), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_flush_buf_with_vaddr_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	uint64_t offset_size;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	uint64_t read_size = 1024, j;
	uint8_t tmp = 55;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		graph_buf.virt_addr[0][j] = tmp;
	}
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		com_buf.virt_addr[j] = tmp;
	}
	offset_size = size;
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test uncached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		graph_buf.virt_addr[0][j] = tmp;
	}
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test uncached common buffer
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		com_buf.virt_addr[j] = tmp;
	}
	offset_size = size;
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	//test contiguous graphic buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)graph_buf.virt_addr[0], 0UL);
	if (graph_buf.virt_addr[0] == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		graph_buf.virt_addr[0][j] = tmp;
	}
	offset_size = graph_buf.size[0];
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], graph_buf.size[0] + graph_buf.size[1]), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_get_buf_info_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	uint64_t test_size;
	uint64_t start_virt;
	uint64_t total_size;
	int64_t out_flags;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t i;

	ASSERT_EQ(hb_mem_module_open(), 0);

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
	}

	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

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
	}

	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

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
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_get_com_buf_with_vaddr_function) {
	uint64_t size = 1024 * 4; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t tmp_vaddr;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test output informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)com_buf.virt_addr, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(info.offset, 0ULL);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	// test output informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	tmp_vaddr = (uint64_t)com_buf.virt_addr + size/2;
	ASSERT_EQ(hb_mem_get_com_buf_with_vaddr((uint64_t)tmp_vaddr, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	ASSERT_EQ(info.offset, tmp_vaddr - (uint64_t)com_buf.virt_addr);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_get_graph_buf_with_vaddr_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	int32_t planes, i;
	size_t luma_size, chroma_size, total_size;
	uint64_t tmp_vaddr;

	ASSERT_EQ(hb_mem_module_open(), 0);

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
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_get_share_info_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	int32_t i;
	int32_t share_client_cnt;
	hb_mem_common_buf_t com_buf = { 0, };
	hb_mem_graphic_buf_t graph_buf = { 0, };
	hb_mem_common_buf_t out_buf[50];

	ASSERT_EQ(hb_mem_module_open(), 0);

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

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_share_info(com_buf.fd, &share_client_cnt), (int32_t)0);
	ASSERT_EQ(share_client_cnt, 1);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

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

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_get_share_info_with_vaddr_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	int32_t i;
	int32_t share_client_cnt;
	hb_mem_common_buf_t com_buf = { 0, };
	hb_mem_graphic_buf_t graph_buf = { 0, };
	hb_mem_common_buf_t out_buf[50];

	ASSERT_EQ(hb_mem_module_open(), 0);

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

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_client_cnt), (int32_t)0);
	ASSERT_EQ(share_client_cnt, 1);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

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

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_wait_share_status_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	int32_t i;
	int32_t share_client_cnt = 0;
	int64_t timeout = 0;
	hb_mem_common_buf_t com_buf = { 0, };
	hb_mem_graphic_buf_t graph_buf = { 0, };
	//hb_mem_common_buf_t out_buf[50];

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		timeout = 0;
		share_client_cnt = 1;
		ASSERT_EQ(hb_mem_wait_share_status(graph_buf.fd[i], share_client_cnt, timeout),
			(int32_t)0);
		share_client_cnt = 2;
		ASSERT_EQ(hb_mem_wait_share_status(graph_buf.fd[i], share_client_cnt, timeout),
			(int32_t)0);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	timeout = 0;
	share_client_cnt = 1;
	ASSERT_EQ(hb_mem_wait_share_status(com_buf.fd, share_client_cnt, timeout),
		(int32_t)0);
	share_client_cnt = 2;
	ASSERT_EQ(hb_mem_wait_share_status(com_buf.fd, share_client_cnt, timeout),
		(int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_wait_share_status_with_vaddr_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	int32_t i;
	int32_t share_client_cnt = 0;
	int64_t timeout = 0;
	hb_mem_common_buf_t com_buf = { 0, };
	hb_mem_graphic_buf_t graph_buf = { 0, };
	//hb_mem_common_buf_t out_buf[50];

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test cached graph buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		timeout = 0;
		share_client_cnt = 1;
		ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)graph_buf.virt_addr[i], share_client_cnt, timeout),
			(int32_t)0);
		share_client_cnt = 2;
		ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)graph_buf.virt_addr[i], share_client_cnt, timeout),
			(int32_t)0);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	timeout = 0;
	share_client_cnt = 1;
	ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)com_buf.virt_addr, share_client_cnt, timeout),
		(int32_t)0);
	share_client_cnt = 2;
	ASSERT_EQ(hb_mem_wait_share_status_with_vaddr((uint64_t)com_buf.virt_addr, share_client_cnt, timeout),
		(int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_free_buf_with_vaddr_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0]), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
}

#define MAX_PROCESS_INFO 16
TEST_F(MemFunctionTest, test_hb_mem_get_buffer_process_info_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	uint64_t size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t graph_outbuf = {0, };
	int32_t pid[MAX_PROCESS_INFO + 1];
	int32_t ret_num, i;

	ASSERT_EQ(hb_mem_module_open(), 0);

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

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_get_buffer_process_info_with_share_id_function) {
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
	ASSERT_EQ(hb_mem_module_open(), 0);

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

TEST_F(MemFunctionTest, test_hb_mem_get_consume_info_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	int32_t i;
	int32_t share_consume_cnt;
	hb_mem_common_buf_t com_buf = { 0, };
	hb_mem_graphic_buf_t graph_buf = { 0, };
	hb_mem_common_buf_t out_buf[50];

	share_consume_cnt = 0;
	ASSERT_EQ(hb_mem_module_open(), 0);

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

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info(com_buf.fd, &share_consume_cnt), (int32_t)0);
	ASSERT_EQ(share_consume_cnt, 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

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

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_wait_consume_status_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	int32_t i;
	int32_t share_consume_cnt = 0;
	int64_t timeout = 0;
	hb_mem_common_buf_t com_buf = { 0, };
	hb_mem_common_buf_t out_buf = { 0, };
	hb_mem_graphic_buf_t graph_buf = { 0, };
	hb_mem_graphic_buf_t graph_outbuf = { 0, };
	//hb_mem_common_buf_t out_buf[50];

	share_consume_cnt = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);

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
		share_consume_cnt = 1;
		ASSERT_EQ(hb_mem_wait_consume_status(graph_buf.fd[i], share_consume_cnt, timeout),
			(int32_t)0);
		share_consume_cnt = 2;
		ASSERT_EQ(hb_mem_wait_consume_status(graph_buf.fd[i], share_consume_cnt, timeout),
			(int32_t)0);
	}
	ASSERT_EQ(hb_mem_dec_consume_cnt(graph_buf.fd[0]), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_outbuf.fd[0]), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout), (int32_t)0);
	ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout), (int32_t)0);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
	timeout = 0;
	share_consume_cnt = 1;
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout), (int32_t)0);
	share_consume_cnt = 2;
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), 0);
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_EQ(hb_mem_wait_consume_status(com_buf.fd, share_consume_cnt, timeout), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_get_consume_info_with_vaddr_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 4; // 4k
	int32_t i;
	int32_t share_consume_cnt;
	hb_mem_common_buf_t com_buf = { 0, };
	hb_mem_graphic_buf_t graph_buf = { 0, };
	hb_mem_common_buf_t out_buf[50];

	share_consume_cnt = 0;
	ASSERT_EQ(hb_mem_module_open(), 0);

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

	// test cached common buffer
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_buf.virt_addr, &share_consume_cnt), (int32_t)0);
	ASSERT_EQ(share_consume_cnt, 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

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
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_wait_consume_status_with_vaddr_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 64; // 4k
	int32_t share_consume_cnt = 0;
	int32_t i;
	int64_t timeout = 0;
	hb_mem_common_buf_t com_buf = { 0, };
	hb_mem_common_buf_t out_buf = { 0, };
	hb_mem_graphic_buf_t graph_buf = { 0, };
	hb_mem_graphic_buf_t graph_outbuf = { 0, };
	//hb_mem_common_buf_t out_buf[50];

	share_consume_cnt = 0;
	ASSERT_EQ(hb_mem_module_open(), 0);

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
		share_consume_cnt = 1;
		ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_buf.virt_addr[i], share_consume_cnt, timeout),
			(int32_t)0);
		share_consume_cnt = 2;
		ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_buf.virt_addr[i], share_consume_cnt, timeout),
			(int32_t)0);
	}
	ASSERT_EQ(hb_mem_dec_consume_cnt(graph_buf.fd[0]), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_outbuf.fd[0]), 0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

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
	share_consume_cnt = 1;
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)0);
	share_consume_cnt = 2;
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), 0);
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_buf.virt_addr, share_consume_cnt, timeout),
		(int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_get_buf_type_with_vaddr_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 64; // 4k
	int32_t i;
	hb_mem_buffer_type_t type;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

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
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);

	// test contiguous graph informations
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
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
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test common informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr, &type), (int32_t)0);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_get_buf_type_and_buf_with_vaddr_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 64; // 4k
	int32_t i;
	hb_mem_buffer_type_t type;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_common_buf_t out_com_buf = {0, };
	hb_mem_graphic_buf_t out_graph_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test uncontiguous graph informations
	memset(&out_com_buf, 0x00, sizeof(out_com_buf));
	memset(&out_graph_buf, 0x00, sizeof(out_graph_buf));
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], &type, NULL, &out_graph_buf), (int32_t)0);
	memset(&out_graph_buf, 0x00, sizeof(out_graph_buf));
	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], &type, &out_com_buf, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type,
					&out_com_buf, NULL), (int32_t)HB_MEM_ERR_INVALID_PARAMS);

		ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i] + 1, &type,
					&out_com_buf, &out_graph_buf), (int32_t)HB_MEM_ERR_INVALID_PARAMS);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);

	// test contiguous graph informations
	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type,
					&out_com_buf, NULL), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		check_graph_buf_change_com_buf(&out_com_buf, &graph_buf, 1);

		ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type,
					&out_com_buf, &out_graph_buf), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		check_graph_buf_change_com_buf(&out_com_buf, &out_graph_buf, 1);

		ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i] + 1, &type,
					&out_com_buf, NULL), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		check_graph_buf_change_com_buf(&out_com_buf, &graph_buf, 1);

		ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i] + 1, &type,
					&out_com_buf, &out_graph_buf), (int32_t)0);
		ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_GRAPHIC);
		check_graph_buf_change_com_buf(&out_com_buf, &out_graph_buf, 1);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test common informations
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr, &type,
			NULL, &out_graph_buf), (int32_t)0);
	check_com_buf_change_graph_buf(&com_buf, &out_graph_buf, 1);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);

	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr, &type,
			&out_com_buf, &out_graph_buf), (int32_t)0);
	check_com_buf_change_graph_buf(&out_com_buf, &out_graph_buf, 1);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);

	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr + 1, &type,
			NULL, &out_graph_buf), (int32_t)0);
	check_com_buf_change_graph_buf(&com_buf, &out_graph_buf, 1);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);

	ASSERT_EQ(hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf.virt_addr + 1, &type,
			&out_com_buf, &out_graph_buf), (int32_t)0);
	check_com_buf_change_graph_buf(&out_com_buf, &out_graph_buf, 1);
	ASSERT_EQ(type, HB_MEM_BUFFER_TYPE_COMMON);

	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_import_com_buf_internal_thread_function) {
	uint64_t size = 1024 * 4; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t in_info = {0, };
	hb_mem_common_buf_t out_info = {0, };
	uint8_t value = 55;
	uint64_t read_size = 1024, i;

	printf("%s [%d:%d] Start test case 1.\n", TAG, getpid(), getppid());
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
	if (in_buf.virt_addr == NULL) {
		return;
	}
	ASSERT_NE((uint64_t)in_buf.virt_addr, 0UL);
	if (in_buf.virt_addr == NULL) {
		return;
	}
	for (i = 0; i < read_size; i++) {
		in_buf.virt_addr[i] = value;
	}
	ASSERT_EQ(hb_mem_get_com_buf(in_buf.fd, &in_info), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test import operation
	ASSERT_EQ(hb_mem_import_com_buf(&in_buf, &out_buf), (int32_t)0);
	ASSERT_NE((uint64_t)out_buf.virt_addr, 0UL);
	if (out_buf.virt_addr == NULL) {
		return;
	}
	for (i = 0; i < read_size; i++) {
		ASSERT_EQ(out_buf.virt_addr[i], value);
	}
	compare_import_common_buf(&in_buf, &out_buf);

	// free previous buffer
	ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
	// get new com info
	ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_info), (int32_t)0);
	for (i = 0; i < read_size; i++) {
		ASSERT_NE((uint64_t)out_info.virt_addr, 0UL);
		ASSERT_EQ(out_info.virt_addr[i], value);
	}
	compare_get_common_buf(&out_buf, &out_info);

	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_import_graph_buf_internal_thread_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	int32_t planes;
	size_t luma_size, chroma_size, total_size;
	hb_mem_graphic_buf_t in_buf = {0, };
	hb_mem_graphic_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t out_buf2 = {0, };
	hb_mem_graphic_buf_t in_info = {0, };
	hb_mem_graphic_buf_t out_info = {0, };
	uint8_t value = 55;
	uint64_t read_size = 1024, i;

	// test internal-thread case 1
	for (format = MEM_PIX_FMT_RGB565; format <= MEM_PIX_FMT_RAW24; format++) {
		printf("%s [%d:%ld] Start Test format %d case 1.\n", TAG, getpid(), gettid(), format);
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &in_buf),
			(int32_t)0);
		ASSERT_NE((uint64_t)in_buf.virt_addr[0], 0UL);
		if (in_buf.virt_addr[0] == NULL) {
			return;
		}
		for (i = 0; i < read_size; i++) {
			in_buf.virt_addr[0][i] = value;
		}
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
		ASSERT_NE((uint64_t)out_buf.virt_addr[0], 0UL);
		if (out_buf.virt_addr[0] == NULL) {
			return;
		}
		for (i = 0; i < read_size; i++) {
			ASSERT_EQ(out_buf.virt_addr[0][i], value);
		}
		compare_import_graphic_buf(&in_buf, &out_buf, planes);

		// free previous buffer
		ASSERT_EQ(hb_mem_free_buf(in_buf.fd[0]), 0);
		// get new com info
		ASSERT_EQ(hb_mem_get_graph_buf(out_buf.fd[0], &out_info), (int32_t)0);
		for (i = 0; i < read_size; i++) {
			ASSERT_NE((uint64_t)out_info.virt_addr[0], 0UL);
			ASSERT_EQ(out_info.virt_addr[0][i], value);
		}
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
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_NE((uint64_t)in_buf.virt_addr[0], 0UL);
		if (in_buf.virt_addr[0] == NULL) {
			return;
		}
		for (i = 0; i < read_size; i++) {
			in_buf.virt_addr[0][i] = value;
		}
		printf("%s [%d:%ld] Import first.\n", TAG, getpid(), gettid());
		in_buf.offset[0] = in_buf.size[0]/2;
		in_buf.offset[1] = in_buf.size[1]/2;
		in_buf.offset[2] = in_buf.size[2]/2;
		ASSERT_EQ(hb_mem_import_graph_buf(&in_buf, &out_buf), (int32_t)0);
		compare_import_graphic_buf(&in_buf, &out_buf, planes);
		ASSERT_NE((uint64_t)out_buf.virt_addr[0], 0UL);
		if (out_buf.virt_addr[0] == NULL) {
			return;
		}
		for (i = 0; i < read_size; i++) {
			ASSERT_EQ(out_buf.virt_addr[0][i], value);
		}

		printf("%s [%d:%ld] Import Second.\n", TAG, getpid(), gettid());
		in_buf.offset[0] = in_buf.size[0]/3;
		in_buf.offset[1] = in_buf.size[1]/3;
		in_buf.offset[2] = in_buf.size[2]/3;
		ASSERT_EQ(hb_mem_import_graph_buf(&in_buf, &out_buf2), (int32_t)0);
		compare_import_graphic_buf(&in_buf, &out_buf2, planes);
		for (i = 0; i < read_size; i++) {
			ASSERT_NE((uint64_t)out_buf2.virt_addr[0], 0UL);
			ASSERT_EQ(out_buf2.virt_addr[0][i], value);
		}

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
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_NE((uint64_t)in_buf.virt_addr[0], 0UL);
		if (in_buf.virt_addr[0] == NULL) {
			return;
		}
		for (i = 0; i < read_size; i++) {
			in_buf.virt_addr[0][i] = value;
		}
		printf("%s [%d:%ld] Import first.\n", TAG, getpid(), gettid());
		ASSERT_EQ(hb_mem_import_graph_buf(&in_buf, &out_buf), (int32_t)0);
		compare_import_graphic_buf(&in_buf, &out_buf, planes);
		ASSERT_NE((uint64_t)out_buf.virt_addr[0], 0UL);
		if (out_buf.virt_addr[0] == NULL) {
			return;
		}
		for (i = 0; i < read_size; i++) {
			ASSERT_EQ(out_buf.virt_addr[0][i], value);
		}

		printf("%s [%d:%ld] Import Second.\n", TAG, getpid(), gettid());
		ASSERT_EQ(hb_mem_import_graph_buf(&out_buf, &out_buf2), (int32_t)0);
		compare_import_graphic_buf(&out_buf, &out_buf2, planes);
		for (i = 0; i < read_size; i++) {
			ASSERT_EQ(out_buf2.virt_addr[0][i], value);
		}

		ASSERT_EQ(hb_mem_free_buf(out_buf2.fd[0]), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(out_buf.fd[0]), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(in_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		ASSERT_EQ(hb_mem_module_close(), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	}
}

TEST_F(MemFunctionTest, test_hb_mem_inc_com_buf_consume_cnt_internal_thread_function) {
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
	ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_info), (int32_t)0);
	compare_get_common_buf(&out_buf, &out_info);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)0);

	//1.4 test after free import buffer
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	//1.5 test after module close
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_inc_graph_buf_consume_cnt_internal_thread_function) {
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
	ASSERT_EQ(hb_mem_get_graph_buf(out_buf.fd[0], &out_info), (int32_t)0);
	compare_get_graphic_buf(&out_buf, &out_info, out_info.plane_cnt);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd[0]), (int32_t)0);

	//1.4 test after free import buffer
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	//1.5 test after module close
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_dec_consume_cnt_internal_thread_function) {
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
	ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_info), (int32_t)0);
	compare_get_common_buf(&out_buf, &out_info);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)0);

	//1.4 test after free import buffer
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	//1.5 test after module close
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_dec_consume_cnt_with_vaddr_internal_thread_function) {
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
	ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_info), (int32_t)0);
	compare_get_common_buf(&out_buf, &out_info);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)out_buf.virt_addr), (int32_t)0);

	//1.4 test after free import buffer
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	//1.5 test after module close
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_pool_create_heap_flag_function) {
	uint64_t size = 1024 * 64, read_size = 1024, j; // 64K
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	uint8_t tmp = 55;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test dma heap type
	size = 1024 * 64; // 64k
	flags |= HB_MEM_USAGE_PRIV_HEAP_DMA;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		com_buf.virt_addr[j] = tmp;
	}
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test carevout heap type
	size = 1024 * 64; // 64k
	flags |= HB_MEM_USAGE_PRIV_HEAP_RESERVED;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		com_buf.virt_addr[j] = tmp;
	}
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test sram heap type
#ifdef HOBOT_J6P
	size = 1024 * 64; // 64k
	flags |= HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		com_buf.virt_addr[j] = tmp;
	}
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
#endif

	// test carevout 2 heap type
	size = 1024 * 64; // 64k
	flags |= HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		com_buf.virt_addr[j] = tmp;
	}
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test default heap type
	size = 1024 * 64; // 64k
	flags |= HB_MEM_USAGE_PRIV_MASK;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
	assert_mem_pool_info(&pool, size, flags);
	ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
	assert_mem_pool_com_info(&pool, &com_buf);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		com_buf.virt_addr[j] = tmp;
	}
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_pool_create_initialized_flag_function) {
	uint64_t i, j, size = 1024 * 640, read_size = size/100, final = 0; // 4k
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
}

TEST_F(MemFunctionTest, test_hb_mem_pool_create_cache_flag_function) {
	uint64_t i, size = 1024 * 64, read_size = 1024, j; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_pool_t pool = {0, };
	uint8_t tmp = 55;

	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);
		// test uncached mem, we should do this with some hardware ip
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN ; // uncached memory
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		for (j = 0; j < read_size; j++) {
			com_buf.virt_addr[j] = tmp;
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);

		// test cached mem, we should do this with some hardware ip
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED; // cached memory
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		for (j = 0; j < read_size; j++) {
			com_buf.virt_addr[j] = tmp;
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_pool_create_read_write_flag_function) {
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
}

TEST_F(MemFunctionTest, test_hb_mem_pool_create_hw_flag_function) {
	uint64_t i, j, k;
	uint64_t size = 1024 * 64, read_size = 1024; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_pool_t pool = {0, };
	uint8_t tmp = 55;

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
			ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
			if (com_buf.virt_addr == NULL) {
				return;
			}
			for (k = 0; k < read_size; k++) {
				com_buf.virt_addr[k] = tmp;
			}
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
			ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);
		}
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_pool_destroy_function) {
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

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_pool_alloc_buf_function) {
	uint64_t i, num, size = 1024 * 1024 * 4, alloc_size, read_size = 1024, j; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_pool_t pool = {0, };
	uint8_t tmp = 55;

	ASSERT_EQ(hb_mem_module_open(), 0);

	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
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
		ASSERT_NE((uint64_t)out_buf.virt_addr, 0UL);
		if (out_buf.virt_addr == NULL) {
			return;
		}
		for (j = 0; j < read_size; j++) {
			out_buf.virt_addr[j] = tmp;
		}
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_pool_free_buf_function) {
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

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_pool_get_info_function) {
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
}

TEST_F(MemFunctionTest, test_hb_mem_create_buf_queue_function) {
	//uint64_t size = 1024 * 64; // 64k
	//int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_buf_queue_t queue = {0, };
	hb_mem_buf_queue_t queue2 = {0, };
	#define QUEUE_BUF_CNT 1000
	hb_mem_buf_queue_t test_queue[QUEUE_BUF_CNT];

	memset(&queue, 0x00, sizeof(queue));
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		memset(&test_queue[i], 0x00, sizeof(test_queue[i]));
	}

	// test after open
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(com_buf);
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
	printf("%s Create buffer queue.\n", TAG);
	queue2.count = QUEUE_ITEM_CNT;
	queue2.item_size = sizeof(com_buf);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue2), (int32_t)0);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_destroy_buf_queue_function) {
	//uint64_t size = 1024 * 4; // 4k
	//int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_buf_queue_t queue;
	#define QUEUE_BUF_CNT 1000
	hb_mem_buf_queue_t test_queue[QUEUE_BUF_CNT];

	memset(&queue, 0x00, sizeof(queue));
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		memset(&test_queue[i], 0x00, sizeof(test_queue[i]));
	}

	// test after open
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(com_buf);
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_dequeue_buf_function) {
	//uint64_t size = 1024 * 4; // 4k
	//int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_buf_queue_t queue;
	int32_t slot = 0;
	int64_t timeout = 0;
	#define QUEUE_BUF_CNT 1000
	hb_mem_buf_queue_t test_queue[QUEUE_BUF_CNT];

	memset(&queue, 0x00, sizeof(queue));
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		memset(&test_queue[i], 0x00, sizeof(test_queue[i]));
	}

	// test after open
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(out_buf);
	printf("%s 1. Abnormal dequeue buffer.\n", TAG);
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);

	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot, &out_buf, timeout), (int32_t)0);
	}
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_queue_buf_function) {
	//uint64_t size = 1024 * 4; // 4k
	//int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_buf_queue_t queue;
	#define QUEUE_BUF_CNT 1000
	hb_mem_buf_queue_t test_queue[QUEUE_BUF_CNT];
	int32_t slot_array[QUEUE_ITEM_CNT];
	int64_t timeout = 0;

	memset(&queue, 0x00, sizeof(queue));
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		memset(&test_queue[i], 0x00, sizeof(test_queue[i]));
	}

	// test after open
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(out_buf);
	printf("%s 1. Abnormal queue buffer.\n", TAG);
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);

	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_queue_buf(&queue, slot_array[i], &in_buf), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_request_buf_function) {
	//uint64_t size = 1024 * 4; // 4k
	//int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_buf_queue_t queue;
	int64_t timeout = 0;
	#define QUEUE_BUF_CNT 1000
	int32_t slot_array[QUEUE_ITEM_CNT];
	hb_mem_buf_queue_t test_queue[QUEUE_BUF_CNT];

	memset(&queue, 0x00, sizeof(queue));
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		memset(&test_queue[i], 0x00, sizeof(test_queue[i]));
	}

	// test after open
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(com_buf);
	printf("%s 1. Abnormal request buffer.\n", TAG);
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Create buffer queue.\n", TAG);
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
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_release_buf_function) {
	//uint64_t size = 1024 * 4; // 4k
	//int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_buf_queue_t queue;
	#define QUEUE_BUF_CNT 1000
	hb_mem_buf_queue_t test_queue[QUEUE_BUF_CNT];
	int32_t slot_array[QUEUE_ITEM_CNT];
	int64_t timeout = 0;


	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		memset(&test_queue[i], 0x00, sizeof(test_queue[i]));
	}

	memset(&queue, 0x00, sizeof(queue));

	// test after open
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(out_buf);
	printf("%s 1. Abnormal queue buffer.\n", TAG);
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Create buffer queue.\n", TAG);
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
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_cancel_buf_function) {
	//uint64_t size = 1024 * 4; // 4k
	//int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t in_buf = {0, };
	hb_mem_buf_queue_t queue;
	#define QUEUE_BUF_CNT 1000
	hb_mem_buf_queue_t test_queue[QUEUE_BUF_CNT];
	int32_t slot_array[QUEUE_ITEM_CNT];
	int64_t timeout = 0;

	memset(&queue, 0x00, sizeof(queue));
	for (int i = 0; i < QUEUE_BUF_CNT; i++) {
		memset(&test_queue[i], 0x00, sizeof(test_queue[i]));
	}

	// test after open
	queue.count = QUEUE_ITEM_CNT;
	queue.item_size = sizeof(out_buf);
	printf("%s 1. Abnormal queue buffer.\n", TAG);
	printf("%s Open module.\n", TAG);
	ASSERT_EQ(hb_mem_module_open(), 0);
	printf("%s Create buffer queue.\n", TAG);
	ASSERT_EQ(hb_mem_create_buf_queue(&queue), (int32_t)0);

	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_dequeue_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_cancel_buf(&queue, slot_array[i]), (int32_t)0);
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
		ASSERT_EQ(hb_mem_request_buf(&queue, &slot_array[i], &out_buf, timeout), (int32_t)0);
	}
	for (uint32_t i = 0; i < queue.count; i++) {
		ASSERT_EQ(hb_mem_release_buf(&queue, slot_array[i]), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_destroy_buf_queue(&queue), (int32_t)0);
	printf("%s Close module.\n", TAG);
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_share_pool_create_heap_flag_function) {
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
}

TEST_F(MemFunctionTest, test_hb_mem_share_pool_create_cache_flag_function) {
	uint64_t i, num = 10, size = 1024 * 4, read_size = 1024, j; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_share_pool_t pool = {0, };
	uint8_t tmp = 55;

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
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		for (j = 0; j < read_size; j++) {
			com_buf.virt_addr[j] = tmp;
		}
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
		ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);

		// test cached mem, we should do this with some hardware ip
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED; // cached memory
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		for (j = 0; j < read_size; j++) {
			com_buf.virt_addr[j] = tmp;
		}
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
		ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_share_pool_create_read_write_flag_function) {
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
}

TEST_F(MemFunctionTest, test_hb_mem_share_pool_create_hw_flag_function) {
	uint64_t i, j, num = 10, k;
	uint64_t size = 1024 * 4, read_size = 1024; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_share_pool_t pool = {0, };
	uint8_t tmp = 55;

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
			ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
			if (com_buf.virt_addr == NULL) {
				return;
			}
			for (k = 0; k < read_size; k++) {
				com_buf.virt_addr[k] = tmp;
			}
			ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
			ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);
		}
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_share_pool_destroy_function) {
	uint32_t num = 10;
	uint64_t size = 1024 * 1024 * 4; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_share_pool_t pool = {0, };
	hb_mem_share_pool_t pool2 = {0, };

	// test after open
	ASSERT_EQ(hb_mem_module_open(), 0);

	// test output informations
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool2), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(pool2.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_share_pool_alloc_buf_function) {
	uint64_t i, num = 10, size = 1024 * 1024 * 4, read_size = 1024, j; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_share_pool_t pool = {0, };
	uint8_t tmp = 55;

	ASSERT_EQ(hb_mem_module_open(), 0);

	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	for (i = 0; i < num; i++) {
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &out_buf), (int32_t)0);
		ASSERT_NE((uint64_t)out_buf.virt_addr, 0UL);
		if (out_buf.virt_addr == NULL) {
			return;
		}
		for (j = 0; j < read_size; j++) {
			out_buf.virt_addr[j] = tmp;
		}
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_share_pool_free_buf_function) {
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

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_share_pool_get_info_function) {
	uint64_t i, size = 1024 * 1024 * 4; // 4M
	uint32_t num = 10;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_share_pool_t pool = {0, };
	hb_mem_share_pool_t out_pool = {0, };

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

//component function test
static void do_alloc_pool_buf_thread_1(void *arg)
{
	uint64_t alloc_size, num, read_size = 1024, i, j;
	MemShareTestContext *ctx = (MemShareTestContext *)arg;
	hb_mem_common_buf_t out_buf[50] = {0, };
	uint8_t tmp = 55;

	ASSERT_EQ(hb_mem_module_open(), 0);

	num = 50;
	alloc_size = ctx->pool.page_size;
	for (i = 0; i < num; i++) {
		ASSERT_EQ(hb_mem_pool_alloc_buf(ctx->pool.fd, alloc_size, &out_buf[i]), (int32_t)0);
		for (j = 0; j < read_size; j++) {
			out_buf[i].virt_addr[j] = tmp;
		}
	}
	for (i = 0; i < num; i++) {
		ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf[i].virt_addr), (int32_t)0);
	}
	ASSERT_EQ(do_sys_command(ctx->com_buf.flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);

	ctx->quit = 1;
	printf("%s [%d:%ld] thread quits.\n", TAG, getpid(), gettid());
}

TEST_F(MemFunctionTest, test_hb_mem_pool_function) {
	uint64_t size = 1024 * 1024 * 4; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	pthread_t thread_id;
	MemShareTestContext *ctx;
	void* retVal;

	ctx = (MemShareTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, sizeof(*ctx));

	ASSERT_EQ(hb_mem_module_open(), 0);

	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_pool_create(size, flags, &ctx->pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(ctx->pool.fd, &ctx->com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	pthread_create(&thread_id, NULL, (void* (*)(void*))do_alloc_pool_buf_thread_1, ctx);

	while (ctx->quit == 0) {
		usleep(10); // 1s
	}

	ASSERT_EQ(hb_mem_pool_destroy(ctx->pool.fd), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	pthread_join(thread_id, &retVal);
	printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);

	free(ctx);
}

static void do_alloc_share_pool_buf_thread_1(void *arg)
{
	uint64_t num, read_size = 1024, i, j;
	MemShareTestContext *ctx = (MemShareTestContext *)arg;
	hb_mem_common_buf_t out_buf[10] = {0, };
	uint8_t tmp = 55;
	int64_t flags;

	ASSERT_EQ(hb_mem_module_open(), 0);

	num = 10;
	for (i = 0; i < num; i++) {
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(ctx->share_pool.fd, &out_buf[i]), (int32_t)0);
		for (j = 0; j < read_size; j++) {
			out_buf[i].virt_addr[j] = tmp;
		}
	}
	flags = out_buf[0].flags;
	for (i = 0; i < num; i++) {
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf[i].virt_addr), (int32_t)0);
	}
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);

	ctx->quit = 1;
	printf("%s [%d:%ld] thread quits.\n", TAG, getpid(), gettid());
}

TEST_F(MemFunctionTest, test_hb_mem_share_pool_thread_function) {
	uint64_t size = 1024 * 1024 * 4; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	int32_t num = 10;
	pthread_t thread_id;
	MemShareTestContext *ctx;
	void* retVal;

	ctx = (MemShareTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, sizeof(*ctx));

	ASSERT_EQ(hb_mem_module_open(), 0);

	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &ctx->share_pool), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	pthread_create(&thread_id, NULL, (void* (*)(void*))do_alloc_share_pool_buf_thread_1, ctx);

	while (ctx->quit == 0) {
		usleep(10); // 1s
	}

	ASSERT_EQ(hb_mem_share_pool_destroy(ctx->share_pool.fd), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	pthread_join(thread_id, &retVal);
	printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);

	free(ctx);
}

TEST_F(MemFunctionTest, test_hb_mem_share_pool_fork_function) {
	int32_t ret, i;
	pid_t child;
	uint64_t size = 1024 * 128, read_size = 1024, j; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t sd[2];
	int32_t status;
	uint8_t tmp = 55;

	socketpair(AF_UNIX, SOCK_STREAM, 0, sd);

	child = fork();
	if (child < 0) {
		printf("%s [%d:%d] Fail to create child process!\n",
			TAG, getpid(), getppid());
		exit(1);
	} else if (child == 0) {
		hb_mem_common_buf_t recv_buf = {0, };
		hb_mem_common_buf_t out_buf = {0, };
		struct msghdr msg;
		struct iovec io;

		printf("%s [%d:%d] In child process.\n",
			TAG, getpid(), getppid());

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
		printf("%s [%d:%d] child recv msg 1\n", TAG, getpid(), getppid());
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_import_com_buf(&recv_buf, &out_buf), (int32_t)0);
		ASSERT_EQ(out_buf.offset, recv_buf.offset);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_NE((uint64_t)out_buf.virt_addr, 0UL);
		if (out_buf.virt_addr == NULL) {
			close(sd[0]);
			return;
		}
		for (j = 0; j < read_size; j++) {
			ASSERT_EQ(out_buf.virt_addr[j], tmp);
		}
		for (j = 0; j < read_size; j++) {
			ASSERT_NE((uint64_t)out_buf.virt_addr, 0UL);
			out_buf.virt_addr[j] = tmp;
		}

		ret = sendmsg(sd[0], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] child send msg 2\n", TAG, getpid(), getppid());

		ret = recvmsg(sd[0], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] child recv msg 3\n", TAG, getpid(), getppid());
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		ret = sendmsg(sd[0], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] child send msg 4\n", TAG, getpid(), getppid());

		ASSERT_EQ(hb_mem_module_close(), 0);
		printf("%s [%d:%d] child quit\n", TAG, getpid(), getppid());
		close(sd[0]);

		// exit(0);
	} else {
		hb_mem_share_pool_t pool = {0, };
		hb_mem_common_buf_t in_buf[5] = {0, };
		hb_mem_common_buf_t recv_buf = {0, };
		struct msghdr msg;
		struct iovec io;

		printf( "%s [%d:%d] In parent process.\n",
			TAG, getpid(), getppid());
		ASSERT_EQ(hb_mem_module_open(), 0);
		flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
		ASSERT_EQ(hb_mem_share_pool_create(5, size, flags, &pool), 0);

		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < 5; i++) {
			ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &in_buf[i]), (int32_t)0);
			printf("hb_mem_share_pool_alloc_buf %d %p\n", i, in_buf[i].virt_addr);
		}
		for (j = 0; j < read_size; j++) {
			in_buf[0].virt_addr[j] = tmp;
		}

		close(sd[0]);
		memset(&msg, 0x00, sizeof(msg));
		msg.msg_name = NULL;
		msg.msg_namelen = 0;
		msg.msg_iov = &io;
		msg.msg_iovlen = 1;

		io.iov_base = &in_buf[0];
		io.iov_len = sizeof(in_buf[0]);

		ret = sendmsg(sd[1], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] parent send msg 1\n", TAG, getpid(), getppid());

		io.iov_base = &recv_buf;
		io.iov_len = sizeof(recv_buf);
		ret = recvmsg(sd[1], &msg, 0);
		ASSERT_NE(ret, 0);
		// ASSERT_EQ(flags, recv_buf.flags);
		// ASSERT_EQ(size, recv_buf.size);
		printf("%s [%d:%d] parent recv msg 2\n", TAG, getpid(), getppid());

		for (i = 0; i < 5; i++) {
			printf("free %d %p\n", i, in_buf[i].virt_addr);
			ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)(in_buf[i].virt_addr)), (int32_t)0);
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_share_pool_get_info(pool.fd, &pool), (int32_t)0);
		ASSERT_EQ(pool.avail_buf_cnt, 4);

		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)(in_buf[0].virt_addr)), (int32_t)HB_MEM_ERR_INVALID_VADDR);

		io.iov_base = &in_buf[0];
		io.iov_len = sizeof(in_buf[0]);
		ret = sendmsg(sd[1], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] parent send msg 3\n", TAG, getpid(), getppid());

		io.iov_base = &recv_buf;
		io.iov_len = sizeof(recv_buf);
		ret = recvmsg(sd[1], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] parent recv msg 4\n", TAG, getpid(), getppid());
		ASSERT_EQ(hb_mem_share_pool_get_info(pool.fd, &pool), (int32_t)0);
		ASSERT_EQ(pool.avail_buf_cnt, 5);

		ASSERT_EQ(hb_mem_share_pool_destroy(pool.fd), (int32_t)0);
		ASSERT_EQ(hb_mem_module_close(), 0);
		waitpid(child, &status, 0);
		close(sd[1]);
		printf("%s [%d:%d] parent quit\n", TAG, getpid(), getppid());
	}
}

static void do_consumer_test(void *arg)
{
	MemQueueTestContext *ctx = (MemQueueTestContext *)arg;
	int32_t slot;
	int64_t timeout = 6000; // 6s
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t out_info = {0, };
	uint64_t startTime, endTime, test_time = 6000000;// 6s

	startTime = get_time_us();
	printf("%s [%d:%ld] Start test %lu.\n", TAG, getpid(), gettid(), startTime);
	ASSERT_EQ(hb_mem_module_open(), 0);

	while (ctx->quit == 0) {
		ASSERT_EQ(hb_mem_request_buf(&ctx->share_queue, &slot, &out_buf, timeout), 0);
		// do test to the buffer
		ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_info), (int32_t)0);
		ASSERT_EQ(out_info.fd, out_buf.fd);
		ASSERT_EQ(out_info.share_id, out_buf.share_id);
		ASSERT_EQ(out_info.flags, out_buf.flags);
		ASSERT_EQ(out_info.size, out_buf.size);
		ASSERT_EQ(out_info.virt_addr, out_buf.virt_addr);
		ASSERT_EQ(out_info.phys_addr, out_buf.phys_addr);
		printf("%s [%d:%ld] out buffer share id %d.\n", TAG, getpid(), gettid(), out_buf.share_id);
		ASSERT_EQ(hb_mem_release_buf(&ctx->share_queue, slot), (int32_t)0);
		usleep(100000); // 100ms

		endTime = get_time_us();
		if (endTime - startTime > test_time) {
			ctx->quit = 1;
			printf("%s [%d:%ld] End test %lu, interval %lu.\n", TAG, getpid(), gettid(), endTime,
				endTime - startTime);
		}
	}

	ASSERT_EQ(hb_mem_module_close(), 0);

	printf("%s [%d:%ld] thread quits.\n", TAG, getpid(), gettid());
}

TEST_F(MemFunctionTest, test_hb_mem_queue_function) {
	uint64_t size = 1024 * 4; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf[QUEUE_ITEM_CNT] = {0, };
	hb_mem_common_buf_t out_info = {0, };
	pthread_t thread_id;
	MemQueueTestContext *ctx;
	void* retVal;
	int32_t i, slot;
	int64_t timeout = 6000; // 6s

	ctx = (MemQueueTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, sizeof(*ctx));

	// test open module again
	printf("%s [%d:%ld] Queue test case.\n", TAG, getpid(), gettid());
	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < QUEUE_ITEM_CNT; i++) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf[i]), 0);
	}
	ctx->share_queue.count = QUEUE_ITEM_CNT;
	ctx->share_queue.item_size = sizeof(com_buf[0]);
	ASSERT_EQ(hb_mem_create_buf_queue(&ctx->share_queue), (int32_t)0);

	pthread_create(&thread_id, NULL, (void* (*)(void*))do_consumer_test, ctx);

	while (ctx->quit == 0) {
		ASSERT_EQ(hb_mem_dequeue_buf(&ctx->share_queue, &slot, &out_info, timeout), (int32_t)0);
		ASSERT_EQ(hb_mem_queue_buf(&ctx->share_queue, slot, &com_buf[slot]), (int32_t)0);
		usleep(100000); // 100ms
	}
	pthread_join(thread_id, &retVal);
	printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);

	for (i = 0; i < QUEUE_ITEM_CNT; i++) {
		ASSERT_EQ(hb_mem_free_buf(com_buf[i].fd), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);

	free(ctx);
}

static void do_import_com_buf_thread_1(void *arg)
{
	MemShareTestContext *ctx = (MemShareTestContext *)arg;
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t out_info = {0, };
	uint64_t read_size = 1024, j;
	uint8_t tmp = 0x55, tmp2 = 0xAA;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test import operation
	//ctx->com_buf.offset = ctx->com_buf.size/2;
	ASSERT_EQ(hb_mem_import_com_buf(&ctx->com_buf, &out_buf), (int32_t)0);
	compare_import_common_buf(&ctx->com_buf, &out_buf);
	ASSERT_EQ(do_sys_command(ctx->com_buf.flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)out_buf.virt_addr, 0UL);
	if (out_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++) {
		ASSERT_EQ(out_buf.virt_addr[j], tmp);
	}
	for (j = 0; j < read_size; j++) {
		out_buf.virt_addr[j] = tmp2;
	}
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_info), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(do_sys_command(ctx->com_buf.flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);

	ctx->quit = 1;
	printf("%s [%d:%ld] thread quits.\n", TAG, getpid(), gettid());
}

TEST_F(MemFunctionTest, test_hb_mem_import_com_buf_thread_function) {
	uint64_t size = 1024 * 64, read_size = 1024, j; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t in_info = {0, };
	pthread_t thread_id;
	MemShareTestContext *ctx;
	void* retVal;
	uint8_t tmp = 0x55, tmp2 = 0xAA;

	ctx = (MemShareTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, sizeof(*ctx));

	printf("%s [%d:%ld] Start test case 1.\n", TAG, getpid(), gettid());
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &ctx->com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(ctx->com_buf.fd, &in_info), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	//ctx->com_buf.flags &= (~HB_MEM_USAGE_CPU_WRITE_OFTEN);
	ASSERT_NE((uint64_t)ctx->com_buf.virt_addr, 0UL);
	if (ctx->com_buf.virt_addr == NULL) {
		free(ctx);
		return;
	}
	for (j = 0; j < read_size; j++) {
		ctx->com_buf.virt_addr[j] = tmp;
	}

	pthread_create(&thread_id, NULL, (void* (*)(void*))do_import_com_buf_thread_1, ctx);

	while (ctx->quit == 0) {
		usleep(10); // 1s
	}

	for (j = 0; j < read_size; j++) {
		ASSERT_EQ(ctx->com_buf.virt_addr[j], tmp2);
	}

	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(ctx->com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	pthread_join(thread_id, &retVal);
	printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);

	free(ctx);
}

TEST_F(MemFunctionTest, test_hb_mem_import_com_buf_fork_function) {
	int32_t ret;
	pid_t child;
	uint64_t size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	int32_t sd[2];
	int32_t status;
	uint64_t read_size = 1024, j;
	uint8_t tmp = 0x55, tmp2 = 0xAA;

	socketpair(AF_UNIX, SOCK_STREAM, 0, sd);

	child = fork();
	if (child < 0) {
		printf("%s [%d:%d] Fail to create child process!\n",
			TAG, getpid(), getppid());
		exit(1);
	} else if (child == 0) {
		hb_mem_common_buf_t recv_buf = {0, };
		hb_mem_common_buf_t out_buf = {0, };
		struct msghdr msg;
		struct iovec io;

		printf("%s [%d:%d] In child process.\n",
			TAG, getpid(), getppid());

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
		ASSERT_EQ(flags, recv_buf.flags);
		ASSERT_EQ(size, recv_buf.size);
		printf("%s [%d:%d] child recv msg 1\n", TAG, getpid(), getppid());

		ASSERT_EQ(hb_mem_import_com_buf(&recv_buf, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_import_com_buf(&recv_buf, &out_buf), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		if (out_buf.virt_addr == NULL) {
			close(sd[0]);
			return;
		}
		for (j = 0; j < read_size; j++) {
			ASSERT_NE((uint64_t)out_buf.virt_addr, 0UL);
			ASSERT_EQ(out_buf.virt_addr[j], tmp);
		}
		for (j = 0; j < read_size; j++) {
			out_buf.virt_addr[j] = tmp2;
		}

		ret = sendmsg(sd[0], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] child send msg 2\n", TAG, getpid(), getppid());

		ret = recvmsg(sd[0], &msg, 0);
		ASSERT_NE(ret, 0);
		ASSERT_EQ(flags, recv_buf.flags);
		ASSERT_EQ(size, recv_buf.size);
		printf("%s [%d:%d] child recv msg 3\n", TAG, getpid(), getppid());
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		ASSERT_EQ(hb_mem_module_close(), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
		printf("%s [%d:%d] child quit\n", TAG, getpid(), getppid());
		close(sd[0]);

		exit(0);
	} else {
		hb_mem_common_buf_t in_buf = {0, };
		hb_mem_common_buf_t recv_buf = {0, };
		struct msghdr msg;
		struct iovec io;

		printf( "%s [%d:%d] In parent process.\n",
			TAG, getpid(), getppid());
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		if (in_buf.virt_addr == NULL) {
			close(sd[0]);
			close(sd[1]);
			return;
		}
		ASSERT_NE((uint64_t)in_buf.virt_addr, 0UL);
		if (in_buf.virt_addr == NULL) {
			close(sd[0]);
			close(sd[1]);
			return;
		}
		for (j = 0; j < read_size; j++) {
			in_buf.virt_addr[j] = tmp;
		}

		close(sd[0]);
		memset(&msg, 0x00, sizeof(msg));
		msg.msg_name = NULL;
		msg.msg_namelen = 0;
		msg.msg_iov = &io;
		msg.msg_iovlen = 1;

		io.iov_base = &in_buf;
		io.iov_len = sizeof(in_buf);

		ret = sendmsg(sd[1], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] parent send msg 1\n", TAG, getpid(), getppid());

		io.iov_base = &recv_buf;
		io.iov_len = sizeof(recv_buf);
		ret = recvmsg(sd[1], &msg, 0);
		ASSERT_NE(ret, 0);
		ASSERT_EQ(flags, recv_buf.flags);
		ASSERT_EQ(size, recv_buf.size);
		printf("%s [%d:%d] parent recv msg 2\n", TAG, getpid(), getppid());
		if (in_buf.virt_addr == NULL) {
			close(sd[1]);
			return;
		}
		for (j = 0; j < read_size; j++) {
			ASSERT_EQ(in_buf.virt_addr[j], tmp2);
		}
		ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		io.iov_base = &in_buf;
		io.iov_len = sizeof(in_buf);
		ret = sendmsg(sd[1], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] parent send msg 3\n", TAG, getpid(), getppid());

		ASSERT_EQ(hb_mem_module_close(), 0);
		printf("%s [%d:%d] parent quit\n", TAG, getpid(), getppid());
		waitpid(child, &status, 0);
		close(sd[1]);
	}
}

static void do_import_graph_buf_thread_1(void *arg)
{
	MemShareTestContext *ctx = (MemShareTestContext *)arg;
	hb_mem_graphic_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t out_info = {0, };
	uint8_t tmp = 0x55, tmp2 = 0xAA;
	uint64_t read_size = 1024, j;
	int32_t i;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test import operation
	ASSERT_EQ(hb_mem_import_graph_buf(&ctx->graph_buf, &out_buf), (int32_t)0);
	compare_import_graphic_buf(&ctx->graph_buf, &out_buf, out_buf.plane_cnt);
	ASSERT_EQ(do_sys_command(ctx->graph_buf.flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE((uint64_t)out_buf.virt_addr, 0UL);
	for (i = 0; i < out_buf.plane_cnt; i++) {
		if (out_buf.virt_addr[0] == NULL) {
			return;
		}
		for (j = 0; j < read_size; j++) {
			ASSERT_EQ(out_buf.virt_addr[i][j], tmp);
		}
	}
	for (i = 0; i < out_buf.plane_cnt; i++) {
		for (j = 0; j < read_size; j++) {
			out_buf.virt_addr[i][j] = tmp2;
		}
	}
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd[0]), 0);
	ASSERT_EQ(hb_mem_get_graph_buf(out_buf.fd[0], &out_info), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(do_sys_command(ctx->graph_buf.flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);

	ctx->quit = 1;
	printf("%s [%d:%ld] thread quits.\n", TAG, getpid(), gettid());
}

TEST_F(MemFunctionTest, test_hb_mem_import_graph_buf_thread_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0, i;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_graphic_buf_t in_info = {0, };
	pthread_t thread_id;
	MemShareTestContext *ctx;
	void* retVal;
	uint64_t read_size = 1024, j;
	uint8_t tmp = 0x55, tmp2 = 0xAA;

	ctx = (MemShareTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);

	printf("%s [%d:%ld] Start test case 1.\n", TAG, getpid(), gettid());
	for (format = MEM_PIX_FMT_RGB565; format <= MEM_PIX_FMT_RAW24; format++) {
		memset(ctx, 0x00, sizeof(*ctx));
		printf("%s [%d:%ld] Start Test format %d scenario 1.\n", TAG, getpid(), gettid(), format);
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &ctx->graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(ctx->graph_buf.fd[0], &in_info), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		for (i = 0; i < ctx->graph_buf.plane_cnt; i++) {
			if (ctx->graph_buf.virt_addr[i] == NULL) {
				return;
			}
			for (j = 0; j < read_size; j++) {
				ctx->graph_buf.virt_addr[i][j] = tmp;
			}
		}

		pthread_create(&thread_id, NULL, (void* (*)(void*))do_import_graph_buf_thread_1, ctx);

		while (ctx->quit == 0) {
			usleep(10); // 1s
		}

		for (i = 0; i < ctx->graph_buf.plane_cnt; i++) {
			for (j = 0; j < read_size; j++) {
				ASSERT_EQ(ctx->graph_buf.virt_addr[i][j], tmp2);
			}
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(ctx->graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		ASSERT_EQ(hb_mem_module_close(), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

		pthread_join(thread_id, &retVal);
		printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
	}
	free(ctx);
}

TEST_F(MemFunctionTest, test_hb_mem_import_graph_buf_fork_function) {
	int32_t ret;
	pid_t child;
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0, i;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_graphic_buf_t in_info = {0, };
	int32_t sd[2];
	int32_t status;
	uint64_t read_size = 1024, j;
	uint8_t tmp = 0x55, tmp2 = 0xAA;

	for (format = MEM_PIX_FMT_RGB565; format <= MEM_PIX_FMT_YUV400; format++) {
		printf("%s [%d:%d] Start Test format %d scenario 1.\n", TAG, getpid(), getppid(), format);
		socketpair(AF_UNIX, SOCK_STREAM, 0, sd);
		child = fork();
		if (child < 0) {
			printf("%s [%d:%d] Fail to create child process!\n",
				TAG, getpid(), getppid());
			exit(1);
		} else if (child == 0) {
			hb_mem_graphic_buf_t recv_buf = {0, };
			hb_mem_graphic_buf_t out_buf = {0, };
			struct msghdr msg;
			struct iovec io;

			printf("%s [%d:%d] In child process.\n",
				TAG, getpid(), getppid());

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
			ASSERT_EQ(flags, recv_buf.flags);
			printf("%s [%d:%d] child recv msg 1\n", TAG, getpid(), getppid());

			ASSERT_EQ(hb_mem_import_graph_buf(&recv_buf, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_import_graph_buf(&recv_buf, &out_buf), (int32_t)0);
			//compare_import_graphic_buf(&recv_buf, &out_buf, out_buf.plane_cnt);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
			for (i = 0; i < out_buf.plane_cnt; i++) {
				ASSERT_NE((uint64_t)out_buf.virt_addr[i], 0UL);
				if (out_buf.virt_addr[i] == NULL) {
					return;
				}
				for (j = 0; j < read_size; j++) {
					ASSERT_EQ(out_buf.virt_addr[i][j], tmp);
				}
			}
			for (i = 0; i < out_buf.plane_cnt; i++) {
				for (j = 0; j < read_size; j++) {
					out_buf.virt_addr[i][j] = tmp2;
				}
			}

			ret = sendmsg(sd[0], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] child send msg 2\n", TAG, getpid(), getppid());

			ret = recvmsg(sd[0], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] child recv msg 3\n", TAG, getpid(), getppid());
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

			ASSERT_EQ(hb_mem_free_buf(out_buf.fd[0]), 0);
			ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

			ASSERT_EQ(hb_mem_module_close(), 0);
			ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
			printf("%s [%d:%d] child quit\n", TAG, getpid(), getppid());
			close(sd[0]);

			exit(0);
		} else {
			hb_mem_graphic_buf_t in_buf = {0, };
			hb_mem_graphic_buf_t recv_buf = {0, };
			struct msghdr msg;
			struct iovec io;

			printf( "%s [%d:%d] In parent process.\n",
				TAG, getpid(), getppid());
			close(sd[0]);

			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &in_buf),
				(int32_t)0);
			ASSERT_EQ(hb_mem_get_graph_buf(in_buf.fd[0], &in_info), (int32_t)0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
			for (i = 0; i < in_info.plane_cnt; i++) {
				for (j = 0; j < read_size; j++) {
					in_info.virt_addr[i][j] = tmp;
				}
			}

			memset(&msg, 0x00, sizeof(msg));
			msg.msg_name = NULL;
			msg.msg_namelen = 0;
			msg.msg_iov = &io;
			msg.msg_iovlen = 1;

			io.iov_base = &in_buf;
			io.iov_len = sizeof(in_buf);

			ret = sendmsg(sd[1], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] parent send msg 1\n", TAG, getpid(), getppid());

			io.iov_base = &recv_buf;
			io.iov_len = sizeof(recv_buf);
			ret = recvmsg(sd[1], &msg, 0);
			printf("%s [%d:%d] parent recv msg 2\n", TAG, getpid(), getppid());

			for (i = 0; i < in_info.plane_cnt; i++) {
				for (j = 0; j < read_size; j++) {
					ASSERT_EQ(in_info.virt_addr[i][j], tmp2);
				}
			}

			ASSERT_EQ(hb_mem_free_buf(in_buf.fd[0]), 0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

			io.iov_base = &in_buf;
			io.iov_len = sizeof(in_buf);
			ret = sendmsg(sd[1], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] parent send msg 3\n", TAG, getpid(), getppid());

			ASSERT_EQ(hb_mem_module_close(), 0);
			printf("%s [%d:%d] parent quit\n", TAG, getpid(), getppid());
			waitpid(child, &status, 0);
			close(sd[1]);
		}
	}
}

static void do_wait_share_com_buf_thread_1(void *arg)
{
	MemShareTestContext *ctx = (MemShareTestContext *)arg;
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t out_info = {0, };
	int32_t share_client_cnt = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test import operation
	ctx->com_buf.offset = ctx->com_buf.size/2;
	ASSERT_EQ(hb_mem_import_com_buf(&ctx->com_buf, &out_buf), (int32_t)0);
	compare_import_common_buf(&ctx->com_buf, &out_buf);
	ASSERT_EQ(do_sys_command(ctx->com_buf.flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ctx->share_client++;
	ASSERT_EQ(hb_mem_get_share_info(ctx->com_buf.fd, &share_client_cnt), (int32_t)0);
	ASSERT_EQ(share_client_cnt, ctx->share_client);

	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ctx->share_client--;
	ASSERT_EQ(hb_mem_get_share_info(ctx->com_buf.fd, &share_client_cnt), (int32_t)0);
	ASSERT_EQ(share_client_cnt, ctx->share_client);
	ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_info), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(do_sys_command(ctx->com_buf.flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);

	ctx->quit = 1;
	printf("%s [%d:%ld] thread quits.\n", TAG, getpid(), gettid());
}

TEST_F(MemFunctionTest, test_hb_mem_com_buf_wait_share_status_thread_function) {
	uint64_t size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t in_info = {0, };
	pthread_t thread_id;
	MemShareTestContext *ctx;
	void* retVal;

	ctx = (MemShareTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, sizeof(*ctx));

	printf("%s [%d:%ld] Start test case 1.\n", TAG, getpid(), gettid());
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &ctx->com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(ctx->com_buf.fd, &in_info), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ctx->com_buf.flags &= (~HB_MEM_USAGE_CPU_WRITE_OFTEN);
	ctx->share_client++;

	pthread_create(&thread_id, NULL, (void* (*)(void*))do_wait_share_com_buf_thread_1, ctx);

	while (ctx->quit == 0) {
		ASSERT_EQ(hb_mem_wait_share_status(ctx->com_buf.fd, 1, 100000), (int32_t)0);
		usleep(10);
	}

	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(ctx->com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	pthread_join(thread_id, &retVal);
	printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);

	free(ctx);
}

TEST_F(MemFunctionTest, test_hb_mem_com_buf_wait_share_status_fork_function) {
	int32_t ret;
	pid_t child;
	uint64_t size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t sd[2];
	int32_t status;

	socketpair(AF_UNIX, SOCK_STREAM, 0, sd);

	child = fork();
	if (child < 0) {
		printf("%s [%d:%d] Fail to create child process!\n",
			TAG, getpid(), getppid());
		exit(1);
	} else if (child == 0) {
		int32_t share_client_cnt;
		hb_mem_common_buf_t recv_buf = {0, };
		hb_mem_common_buf_t out_buf = {0, };
		struct msghdr msg;
		struct iovec io;

		printf("%s [%d:%d] In child process.\n",
			TAG, getpid(), getppid());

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
		ASSERT_EQ(flags, recv_buf.flags);
		ASSERT_EQ(size, recv_buf.size);
		printf("%s [%d:%d] child recv msg 1\n", TAG, getpid(), getppid());

		ASSERT_EQ(hb_mem_wait_share_status(recv_buf.fd, 0, -1), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
		ASSERT_EQ(hb_mem_module_open(), 0);
		recv_buf.offset = recv_buf.size/2;
		ASSERT_EQ(hb_mem_import_com_buf(&recv_buf, &out_buf), (int32_t)0);
		ASSERT_EQ(out_buf.offset, recv_buf.offset);
		ASSERT_EQ(hb_mem_get_share_info(out_buf.fd, &share_client_cnt), (int32_t)0);
		ASSERT_EQ(share_client_cnt, 2);
		//compare_import_common_buf(&recv_buf, &out_buf);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		ret = sendmsg(sd[0], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] child send msg 2\n", TAG, getpid(), getppid());

		ASSERT_EQ(hb_mem_wait_share_status(out_buf.fd, 1, -1), (int32_t)0);
		printf("%s [%d:%d] wait share status successfully\n", TAG, getpid(), getppid());
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		ret = recvmsg(sd[0], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] child recv msg 3\n", TAG, getpid(), getppid());
		ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		ASSERT_EQ(hb_mem_module_close(), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
		printf("%s [%d:%d] child quit\n", TAG, getpid(), getppid());
		close(sd[0]);

		exit(0);
	} else {
		hb_mem_common_buf_t in_buf = {0, };
		hb_mem_common_buf_t recv_buf = {0, };
		struct msghdr msg;
		struct iovec io;

		printf( "%s [%d:%d] In parent process.\n",
			TAG, getpid(), getppid());
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		close(sd[0]);
		memset(&msg, 0x00, sizeof(msg));
		msg.msg_name = NULL;
		msg.msg_namelen = 0;
		msg.msg_iov = &io;
		msg.msg_iovlen = 1;

		io.iov_base = &in_buf;
		io.iov_len = sizeof(in_buf);

		ret = sendmsg(sd[1], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] parent send msg 1\n", TAG, getpid(), getppid());

		io.iov_base = &recv_buf;
		io.iov_len = sizeof(recv_buf);
		ret = recvmsg(sd[1], &msg, 0);
		ASSERT_NE(ret, 0);
		ASSERT_EQ(flags, recv_buf.flags);
		ASSERT_EQ(size, recv_buf.size);
		printf("%s [%d:%d] parent recv msg 2\n", TAG, getpid(), getppid());

		ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		io.iov_base = &in_buf;
		io.iov_len = sizeof(in_buf);
		ret = sendmsg(sd[1], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] parent send msg 3\n", TAG, getpid(), getppid());

		ASSERT_EQ(hb_mem_module_close(), 0);
		printf("%s [%d:%d] parent quit\n", TAG, getpid(), getppid());
		waitpid(child, &status, 0);
		close(sd[1]);
	}
}

static void do_wait_share_graph_buf_thread_1(void *arg)
{
	MemShareTestContext *ctx = (MemShareTestContext *)arg;
	hb_mem_graphic_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t out_info = {0, };
	int32_t share_client_cnt = 0;
	int32_t i;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test import operation
	ASSERT_EQ(hb_mem_import_graph_buf(&ctx->graph_buf, &out_buf), (int32_t)0);
	compare_import_graphic_buf(&ctx->graph_buf, &out_buf, out_buf.plane_cnt);
	ASSERT_EQ(do_sys_command(ctx->graph_buf.flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ctx->share_client++;
	for (i = 0; i < ctx->graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_share_info(ctx->graph_buf.fd[i], &share_client_cnt), (int32_t)0);
		ASSERT_EQ(share_client_cnt, ctx->share_client);
	}

	ASSERT_EQ(hb_mem_free_buf(out_buf.fd[0]), 0);
	ctx->share_client--;
	for (i = 0; i < ctx->graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_share_info(ctx->graph_buf.fd[i], &share_client_cnt), (int32_t)0);
		ASSERT_EQ(share_client_cnt, ctx->share_client);
	}
	ASSERT_EQ(hb_mem_get_graph_buf(out_buf.fd[0], &out_info), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(do_sys_command(ctx->com_buf.flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);

	ctx->quit = 1;
	printf("%s [%d:%ld] thread quits.\n", TAG, getpid(), gettid());
}

TEST_F(MemFunctionTest, test_hb_mem_graph_buf_wait_share_status_thread_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_graphic_buf_t in_info = {0, };
	pthread_t thread_id;
	MemShareTestContext *ctx;
	void* retVal;

	ctx = (MemShareTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	for (format = MEM_PIX_FMT_RGB565; format <= MEM_PIX_FMT_RAW24; format++) {
		memset(ctx, 0x00, sizeof(*ctx));

		printf("%s [%d:%ld] Start test case 1.\n", TAG, getpid(), gettid());
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &ctx->graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(ctx->graph_buf.fd[0], &in_info), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ctx->share_client++;

		pthread_create(&thread_id, NULL, (void* (*)(void*))do_wait_share_graph_buf_thread_1, ctx);

		while (ctx->quit == 0) {
			ASSERT_EQ(hb_mem_wait_share_status(ctx->graph_buf.fd[0], 1, 100000), (int32_t)0);
			usleep(10);
		}

		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(ctx->graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		ASSERT_EQ(hb_mem_module_close(), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

		pthread_join(thread_id, &retVal);
		printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
	}

	free(ctx);
}

TEST_F(MemFunctionTest, test_hb_mem_graph_buf_wait_share_status_fork_function) {
	int32_t ret;
	pid_t child;
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_graphic_buf_t in_info = {0, };
	int32_t sd[2];
	int32_t status;

	for (format = MEM_PIX_FMT_RGB565; format <= MEM_PIX_FMT_YUV400; format++) {
		printf("%s [%d:%d] Start Test format %d scenario 1.\n", TAG, getpid(), getppid(), format);
		socketpair(AF_UNIX, SOCK_STREAM, 0, sd);
		child = fork();
		if (child < 0) {
			printf("%s [%d:%d] Fail to create child process!\n",
				TAG, getpid(), getppid());
			exit(1);
		} else if (child == 0) {
			hb_mem_graphic_buf_t recv_buf = {0, };
			hb_mem_graphic_buf_t out_buf = {0, };
			struct msghdr msg;
			struct iovec io;

			printf("%s [%d:%d] In child process.\n",
				TAG, getpid(), getppid());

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
			ASSERT_EQ(flags, recv_buf.flags);
			printf("%s [%d:%d] child recv msg 1\n", TAG, getpid(), getppid());

			ASSERT_EQ(hb_mem_import_graph_buf(&recv_buf, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
			ASSERT_EQ(hb_mem_module_open(), 0);
			recv_buf.offset[0] = recv_buf.size[0]/2;
			recv_buf.offset[1] = recv_buf.size[1]/2;
			recv_buf.offset[2] = recv_buf.size[2]/2;
			ASSERT_EQ(hb_mem_import_graph_buf(&recv_buf, &out_buf), (int32_t)0);
			//compare_import_graphic_buf(&recv_buf, &out_buf, out_buf.plane_cnt);
			ASSERT_EQ(out_buf.offset[0], recv_buf.offset[0]);
			ASSERT_EQ(out_buf.offset[1], recv_buf.offset[1]);
			ASSERT_EQ(out_buf.offset[2], recv_buf.offset[2]);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

			ret = sendmsg(sd[0], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] child send msg 2\n", TAG, getpid(), getppid());

			ASSERT_EQ(hb_mem_free_buf(out_buf.fd[0]), 0);
			ret = recvmsg(sd[0], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] child recv msg 3\n", TAG, getpid(), getppid());
			ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

			ASSERT_EQ(hb_mem_module_close(), 0);
			ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
			printf("%s [%d:%d] child quit\n", TAG, getpid(), getppid());
			close(sd[0]);

			exit(0);
		} else {
			hb_mem_graphic_buf_t in_buf = {0, };
			hb_mem_graphic_buf_t recv_buf = {0, };
			struct msghdr msg;
			struct iovec io;

			printf( "%s [%d:%d] In parent process.\n",
				TAG, getpid(), getppid());
			close(sd[0]);

			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &in_buf),
				(int32_t)0);
			ASSERT_EQ(hb_mem_get_graph_buf(in_buf.fd[0], &in_info), (int32_t)0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

			memset(&msg, 0x00, sizeof(msg));
			msg.msg_name = NULL;
			msg.msg_namelen = 0;
			msg.msg_iov = &io;
			msg.msg_iovlen = 1;

			io.iov_base = &in_buf;
			io.iov_len = sizeof(in_buf);

			ret = sendmsg(sd[1], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] parent send msg 1\n", TAG, getpid(), getppid());

			io.iov_base = &recv_buf;
			io.iov_len = sizeof(recv_buf);
			ret = recvmsg(sd[1], &msg, 0);
			printf("%s [%d:%d] parent recv msg 2\n", TAG, getpid(), getppid());

			ASSERT_EQ(hb_mem_wait_share_status(in_buf.fd[0], 1, -1), (int32_t)0);

			ASSERT_EQ(hb_mem_free_buf(in_buf.fd[0]), 0);
			ret = sendmsg(sd[1], &msg, 0);
			printf("%s [%d:%d] parent send msg 3\n", TAG, getpid(), getppid());
			ASSERT_EQ(hb_mem_module_close(), 0);
			printf("%s [%d:%d] parent quit\n", TAG, getpid(), getppid());
			waitpid(child, &status, 0);
			close(sd[1]);
		}
	}
}

static void do_inc_com_buf_consume_cnt_thread_1(void *arg)
{
	MemShareTestContext *ctx = (MemShareTestContext *)arg;
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t out_info = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test import operation
	ctx->com_buf.offset = ctx->com_buf.size/2;
	ASSERT_EQ(hb_mem_import_com_buf(&ctx->com_buf, &out_buf), (int32_t)0);
	compare_import_common_buf(&ctx->com_buf, &out_buf);
	ASSERT_EQ(do_sys_command(ctx->com_buf.flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);

	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_info), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(do_sys_command(ctx->com_buf.flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);

	ctx->quit = 1;
	printf("%s [%d:%ld] thread quits.\n", TAG, getpid(), gettid());
}

TEST_F(MemFunctionTest, test_hb_mem_inc_com_buf_consume_cnt_thread_function) {
	uint64_t size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t in_info = {0, };
	pthread_t thread_id;
	MemShareTestContext *ctx;
	void* retVal;

	ctx = (MemShareTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, sizeof(*ctx));

	printf("%s [%d:%ld] Start test case 1.\n", TAG, getpid(), gettid());
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &ctx->com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(ctx->com_buf.fd, &in_info), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ctx->com_buf.flags &= (~HB_MEM_USAGE_CPU_WRITE_OFTEN);

	pthread_create(&thread_id, NULL, (void* (*)(void*))do_inc_com_buf_consume_cnt_thread_1, ctx);

	while (ctx->quit == 0) {
		usleep(10); // 1s
	}

	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(ctx->com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	pthread_join(thread_id, &retVal);
	printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);

	free(ctx);
}

TEST_F(MemFunctionTest, test_hb_mem_inc_com_buf_consume_cnt_fork_function) {
	int32_t ret;
	pid_t child;
	uint64_t size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t sd[2];
	int32_t status;

	socketpair(AF_UNIX, SOCK_STREAM, 0, sd);

	child = fork();
	if (child < 0) {
		printf("%s [%d:%d] Fail to create child process!\n",
			TAG, getpid(), getppid());
		exit(1);
	} else if (child == 0) {
		hb_mem_common_buf_t recv_buf = {0, };
		hb_mem_common_buf_t out_buf = {0, };
		struct msghdr msg;
		struct iovec io;

		printf("%s [%d:%d] In child process.\n",
			TAG, getpid(), getppid());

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
		ASSERT_EQ(flags, recv_buf.flags);
		ASSERT_EQ(size, recv_buf.size);
		printf("%s [%d:%d] child recv msg 1\n", TAG, getpid(), getppid());

		ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&recv_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
		ASSERT_EQ(hb_mem_module_open(), 0);
		recv_buf.offset = recv_buf.size/2;
		ASSERT_EQ(hb_mem_import_com_buf(&recv_buf, &out_buf), (int32_t)0);
		ASSERT_EQ(out_buf.offset, recv_buf.offset);
		//compare_import_common_buf(&recv_buf, &out_buf);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);

		ret = sendmsg(sd[0], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] child send msg 2\n", TAG, getpid(), getppid());

		ret = recvmsg(sd[0], &msg, 0);
		ASSERT_NE(ret, 0);
		ASSERT_EQ(flags, recv_buf.flags);
		ASSERT_EQ(size, recv_buf.size);
		printf("%s [%d:%d] child recv msg 3\n", TAG, getpid(), getppid());
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)0);
		ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		ASSERT_EQ(hb_mem_module_close(), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
		printf("%s [%d:%d] child quit\n", TAG, getpid(), getppid());
		close(sd[0]);

		exit(0);
	} else {
		hb_mem_common_buf_t in_buf = {0, };
		hb_mem_common_buf_t recv_buf = {0, };
		struct msghdr msg;
		struct iovec io;

		printf( "%s [%d:%d] In parent process.\n",
			TAG, getpid(), getppid());
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		close(sd[0]);
		memset(&msg, 0x00, sizeof(msg));
		msg.msg_name = NULL;
		msg.msg_namelen = 0;
		msg.msg_iov = &io;
		msg.msg_iovlen = 1;

		io.iov_base = &in_buf;
		io.iov_len = sizeof(in_buf);

		ret = sendmsg(sd[1], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] parent send msg 1\n", TAG, getpid(), getppid());

		io.iov_base = &recv_buf;
		io.iov_len = sizeof(recv_buf);
		ret = recvmsg(sd[1], &msg, 0);
		ASSERT_NE(ret, 0);
		ASSERT_EQ(flags, recv_buf.flags);
		ASSERT_EQ(size, recv_buf.size);
		printf("%s [%d:%d] parent recv msg 2\n", TAG, getpid(), getppid());

		ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		io.iov_base = &in_buf;
		io.iov_len = sizeof(in_buf);
		ret = sendmsg(sd[1], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] parent send msg 3\n", TAG, getpid(), getppid());

		ASSERT_EQ(hb_mem_module_close(), 0);
		printf("%s [%d:%d] parent quit\n", TAG, getpid(), getppid());
		waitpid(child, &status, 0);
		close(sd[1]);
	}
}

static void do_inc_graph_buf_consume_cnt_thread_1(void *arg) {
	MemShareTestContext *ctx = (MemShareTestContext *)arg;
	hb_mem_graphic_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t out_info = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test import operation
	ASSERT_EQ(hb_mem_import_graph_buf(&ctx->graph_buf, &out_buf), (int32_t)0);
	compare_import_graphic_buf(&ctx->graph_buf, &out_buf, out_buf.plane_cnt);
	ASSERT_EQ(do_sys_command(ctx->graph_buf.flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&out_buf), (int32_t)0);

	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd[0]), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd[0]), 0);
	ASSERT_EQ(hb_mem_get_graph_buf(out_buf.fd[0], &out_info), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(do_sys_command(ctx->graph_buf.flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);

	ctx->quit = 1;
	printf("%s [%d:%ld] thread quits.\n", TAG, getpid(), gettid());
}

TEST_F(MemFunctionTest, test_hb_mem_inc_graph_buf_consume_cnt_thread_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_graphic_buf_t in_info = {0, };
	pthread_t thread_id;
	MemShareTestContext *ctx;
	void* retVal;

	ctx = (MemShareTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);

	for (format = MEM_PIX_FMT_RGB565; format <= MEM_PIX_FMT_RAW24; format++) {
		memset(ctx, 0x00, sizeof(*ctx));

		printf("%s [%d:%ld] Start test case 1.\n", TAG, getpid(), gettid());
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &ctx->graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(ctx->graph_buf.fd[0], &in_info), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		pthread_create(&thread_id, NULL, (void* (*)(void*))do_inc_graph_buf_consume_cnt_thread_1, ctx);

		while (ctx->quit == 0) {
			usleep(10); // 1s
		}

		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(ctx->graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		ASSERT_EQ(hb_mem_module_close(), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

		pthread_join(thread_id, &retVal);
		printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
	}

	free(ctx);
}

TEST_F(MemFunctionTest, test_hb_mem_inc_graph_buf_consume_cnt_fork_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int32_t ret;
	pid_t child;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t sd[2];
	int32_t status;

	for (format = MEM_PIX_FMT_RGB565; format <= MEM_PIX_FMT_YUV400; format++) {
		socketpair(AF_UNIX, SOCK_STREAM, 0, sd);

		child = fork();
		if (child < 0) {
			printf("%s [%d:%d] Fail to create child process!\n",
				TAG, getpid(), getppid());
			exit(1);
		} else if (child == 0) {
			hb_mem_graphic_buf_t recv_buf = {0, };
			hb_mem_graphic_buf_t out_buf = {0, };
			struct msghdr msg;
			struct iovec io;

			printf("%s [%d:%d] In child process.\n",
				TAG, getpid(), getppid());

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
			ASSERT_EQ(flags, recv_buf.flags);
			printf("%s [%d:%d] child recv msg 1\n", TAG, getpid(), getppid());

			ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&recv_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_import_graph_buf(&recv_buf, &out_buf), (int32_t)0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

			ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&out_buf), (int32_t)0);

			ret = sendmsg(sd[0], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] child send msg 2\n", TAG, getpid(), getppid());

			ret = recvmsg(sd[0], &msg, 0);
			ASSERT_NE(ret, 0);
			ASSERT_EQ(flags, recv_buf.flags);
			printf("%s [%d:%d] child recv msg 3\n", TAG, getpid(), getppid());
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

			ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd[0]), (int32_t)0);
			ASSERT_EQ(hb_mem_free_buf(out_buf.fd[0]), 0);
			ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

			ASSERT_EQ(hb_mem_module_close(), 0);
			ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
			printf("%s [%d:%d] child quit\n", TAG, getpid(), getppid());
			close(sd[0]);

			exit(0);
		} else {
			hb_mem_graphic_buf_t in_buf = {0, };
			hb_mem_graphic_buf_t recv_buf = {0, };
			struct msghdr msg;
			struct iovec io;

			printf( "%s [%d:%d] In parent process.\n",
				TAG, getpid(), getppid());
			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &in_buf),
				(int32_t)0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

			close(sd[0]);
			memset(&msg, 0x00, sizeof(msg));
			msg.msg_name = NULL;
			msg.msg_namelen = 0;
			msg.msg_iov = &io;
			msg.msg_iovlen = 1;

			io.iov_base = &in_buf;
			io.iov_len = sizeof(in_buf);

			ret = sendmsg(sd[1], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] parent send msg 1\n", TAG, getpid(), getppid());

			io.iov_base = &recv_buf;
			io.iov_len = sizeof(recv_buf);
			ret = recvmsg(sd[1], &msg, 0);
			ASSERT_NE(ret, 0);
			ASSERT_EQ(flags, recv_buf.flags);
			printf("%s [%d:%d] parent recv msg 2\n", TAG, getpid(), getppid());

			ASSERT_EQ(hb_mem_free_buf(in_buf.fd[0]), 0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

			io.iov_base = &in_buf;
			io.iov_len = sizeof(in_buf);
			ret = sendmsg(sd[1], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] parent send msg 3\n", TAG, getpid(), getppid());

			ASSERT_EQ(hb_mem_module_close(), 0);
			printf("%s [%d:%d] parent quit\n", TAG, getpid(), getppid());
			waitpid(child, &status, 0);
			close(sd[1]);
		}
	}
}

static void do_wait_com_buf_consume_status_thread_1(void *arg)
{
	MemShareTestContext *ctx = (MemShareTestContext *)arg;
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_common_buf_t out_info = {0, };
	int32_t share_client_cnt = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test import operation
	ctx->com_buf.offset = ctx->com_buf.size/2;
	ASSERT_EQ(hb_mem_import_com_buf(&ctx->com_buf, &out_buf), (int32_t)0);
	compare_import_common_buf(&ctx->com_buf, &out_buf);
	ASSERT_EQ(do_sys_command(ctx->com_buf.flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);
	ctx->share_client++;
	ASSERT_EQ(hb_mem_get_consume_info(ctx->com_buf.fd, &share_client_cnt), (int32_t)0);
	ASSERT_EQ(share_client_cnt, ctx->share_client);

	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_get_consume_info(ctx->com_buf.fd, &share_client_cnt), (int32_t)0);
	ctx->share_client--;
	ASSERT_EQ(share_client_cnt, ctx->share_client);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	ASSERT_EQ(hb_mem_get_com_buf(out_buf.fd, &out_info), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(do_sys_command(ctx->com_buf.flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);

	ctx->quit = 1;
	printf("%s [%d:%ld] thread quits.\n", TAG, getpid(), gettid());
}

TEST_F(MemFunctionTest, test_hb_mem_com_buf_wait_consume_status_thread_function) {
	uint64_t size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t in_info = {0, };
	pthread_t thread_id;
	MemShareTestContext *ctx;
	void* retVal;

	ctx = (MemShareTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, sizeof(*ctx));

	printf("%s [%d:%ld] Start test case 1.\n", TAG, getpid(), gettid());
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &ctx->com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(ctx->com_buf.fd, &in_info), (int32_t)0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ctx->com_buf.flags &= (~HB_MEM_USAGE_CPU_WRITE_OFTEN);
	//ctx->share_client++;

	pthread_create(&thread_id, NULL, (void* (*)(void*))do_wait_com_buf_consume_status_thread_1, ctx);

	while (ctx->quit == 0) {
		ASSERT_EQ(hb_mem_wait_consume_status(ctx->com_buf.fd, 0, 100000), (int32_t)0);
		usleep(10);
	}

	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(ctx->com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	pthread_join(thread_id, &retVal);
	printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);

	free(ctx);
}

TEST_F(MemFunctionTest, test_hb_mem_com_buf_wait_consume_status_fork_function) {
	int32_t ret;
	pid_t child;
	uint64_t size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t sd[2];
	int32_t status;

	socketpair(AF_UNIX, SOCK_STREAM, 0, sd);

	child = fork();
	if (child < 0) {
		printf("%s [%d:%d] Fail to create child process!\n",
			TAG, getpid(), getppid());
		exit(1);
	} else if (child == 0) {
		hb_mem_common_buf_t recv_buf = {0, };
		hb_mem_common_buf_t out_buf = {0, };
		struct msghdr msg;
		struct iovec io;

		printf("%s [%d:%d] In child process.\n",
			TAG, getpid(), getppid());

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
		ASSERT_EQ(flags, recv_buf.flags);
		ASSERT_EQ(size, recv_buf.size);
		printf("%s [%d:%d] child recv msg 1\n", TAG, getpid(), getppid());
		ASSERT_EQ(hb_mem_wait_consume_status(recv_buf.fd, 0, -1), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
		ASSERT_EQ(hb_mem_module_open(), 0);
		recv_buf.offset = recv_buf.size/2;
		ASSERT_EQ(hb_mem_import_com_buf(&recv_buf, &out_buf), (int32_t)0);
		ASSERT_EQ(out_buf.offset, recv_buf.offset);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_inc_com_buf_consume_cnt(&out_buf), (int32_t)0);

		ret = sendmsg(sd[0], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] child send msg 2\n", TAG, getpid(), getppid());

		ret = recvmsg(sd[0], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] child recv msg 3\n", TAG, getpid(), getppid());
		ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd), (int32_t)0);

		ret = sendmsg(sd[0], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] child send msg 4\n", TAG, getpid(), getppid());

		ret = recvmsg(sd[0], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] child recv msg 5\n", TAG, getpid(), getppid());
		ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		ret = sendmsg(sd[0], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] child send msg 6\n", TAG, getpid(), getppid());

		ASSERT_EQ(hb_mem_module_close(), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
		printf("%s [%d:%d] child quit\n", TAG, getpid(), getppid());
		close(sd[0]);

		exit(0);
	} else {
		hb_mem_common_buf_t in_buf = {0, };
		hb_mem_common_buf_t recv_buf = {0, };
		struct msghdr msg;
		struct iovec io;

		printf( "%s [%d:%d] In parent process.\n",
			TAG, getpid(), getppid());
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &in_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		close(sd[0]);
		memset(&msg, 0x00, sizeof(msg));
		msg.msg_name = NULL;
		msg.msg_namelen = 0;
		msg.msg_iov = &io;
		msg.msg_iovlen = 1;

		io.iov_base = &in_buf;
		io.iov_len = sizeof(in_buf);

		ret = sendmsg(sd[1], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] parent send msg 1\n", TAG, getpid(), getppid());

		io.iov_base = &recv_buf;
		io.iov_len = sizeof(recv_buf);
		ret = recvmsg(sd[1], &msg, 0);
		ASSERT_NE(ret, 0);
		ASSERT_EQ(flags, recv_buf.flags);
		ASSERT_EQ(size, recv_buf.size);
		printf("%s [%d:%d] parent recv msg 2\n", TAG, getpid(), getppid());

		io.iov_base = &in_buf;
		io.iov_len = sizeof(in_buf);
		ret = sendmsg(sd[1], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] parent send msg 3\n", TAG, getpid(), getppid());

		ASSERT_EQ(hb_mem_wait_consume_status(in_buf.fd, 0, 100000), (int32_t)0);

		io.iov_base = &recv_buf;
		io.iov_len = sizeof(recv_buf);
		ret = recvmsg(sd[1], &msg, 0);
		ASSERT_NE(ret, 0);
		ASSERT_EQ(flags, recv_buf.flags);
		ASSERT_EQ(size, recv_buf.size);
		printf("%s [%d:%d] parent recv msg 4\n", TAG, getpid(), getppid());

		ASSERT_EQ(hb_mem_free_buf(in_buf.fd), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		io.iov_base = &in_buf;
		io.iov_len = sizeof(in_buf);
		ret = sendmsg(sd[1], &msg, 0);
		ASSERT_NE(ret, 0);
		printf("%s [%d:%d] parent send msg 5\n", TAG, getpid(), getppid());

		io.iov_base = &recv_buf;
		io.iov_len = sizeof(recv_buf);
		ret = recvmsg(sd[1], &msg, 0);
		ASSERT_NE(ret, 0);
		ASSERT_EQ(flags, recv_buf.flags);
		ASSERT_EQ(size, recv_buf.size);
		printf("%s [%d:%d] parent recv msg 6\n", TAG, getpid(), getppid());

		ASSERT_EQ(hb_mem_module_close(), 0);
		printf("%s [%d:%d] parent quit\n", TAG, getpid(), getppid());
		waitpid(child, &status, 0);
		close(sd[1]);
	}
}

static void do_wait_graph_buf_consume_status_thread_1(void *arg)
{
	MemShareTestContext *ctx = (MemShareTestContext *)arg;
	hb_mem_graphic_buf_t out_buf = {0, };
	hb_mem_graphic_buf_t out_info = {0, };
	int32_t share_client_cnt = 0, i;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test import operation
	ASSERT_EQ(hb_mem_import_graph_buf(&ctx->graph_buf, &out_buf), (int32_t)0);
	compare_import_graphic_buf(&ctx->graph_buf, &out_buf, out_buf.plane_cnt);
	ASSERT_EQ(do_sys_command(ctx->graph_buf.flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&out_buf), (int32_t)0);
	ctx->share_client++;
	for (i = 0; i < out_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_consume_info(out_buf.fd[i], &share_client_cnt), (int32_t)0);
		ASSERT_EQ(share_client_cnt, ctx->share_client);
	}

	ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd[0]), (int32_t)0);
	ctx->share_client--;
	for (i = 0; i < out_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_get_consume_info(out_buf.fd[i], &share_client_cnt), (int32_t)0);
		ASSERT_EQ(share_client_cnt, ctx->share_client);
	}
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd[0]), 0);
	ASSERT_EQ(do_sys_command(out_buf.flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_graph_buf(out_buf.fd[0], &out_info), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(do_sys_command(out_buf.flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);

	ctx->quit = 1;
	printf("%s [%d:%ld] thread quits.\n", TAG, getpid(), gettid());
}

TEST_F(MemFunctionTest, test_hb_mem_graph_buf_wait_consume_status_thread_function) {
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_graphic_buf_t in_info = {0, };
	pthread_t thread_id;
	MemShareTestContext *ctx;
	void* retVal;

	ctx = (MemShareTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);

	printf("%s [%d:%ld] Start test case 1.\n", TAG, getpid(), gettid());
	for (format = MEM_PIX_FMT_RGB565; format <= MEM_PIX_FMT_RAW24; format++) {
		memset(ctx, 0x00, sizeof(*ctx));
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &ctx->graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(ctx->graph_buf.fd[0], &in_info), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		//ctx->share_client++;

		pthread_create(&thread_id, NULL, (void* (*)(void*))do_wait_graph_buf_consume_status_thread_1, ctx);

		while (ctx->quit == 0) {
			ASSERT_EQ(hb_mem_wait_consume_status(ctx->graph_buf.fd[0], 0, 100000), (int32_t)0);
			usleep(10);
		}

		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(ctx->graph_buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		ASSERT_EQ(hb_mem_module_close(), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

		pthread_join(thread_id, &retVal);
		printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
	}

	free(ctx);
}

TEST_F(MemFunctionTest, test_hb_mem_graph_buf_wait_consume_status_fork_function) {
	int32_t ret;
	pid_t child;
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t sd[2];
	int32_t status;

	for (format = MEM_PIX_FMT_RGB565; format <= MEM_PIX_FMT_YUV400; format++) {
		socketpair(AF_UNIX, SOCK_STREAM, 0, sd);

		child = fork();
		if (child < 0) {
			printf("%s [%d:%d] Fail to create child process!\n",
				TAG, getpid(), getppid());
			exit(1);
		} else if (child == 0) {
			hb_mem_graphic_buf_t recv_buf = {0, };
			hb_mem_graphic_buf_t out_buf = {0, };
			struct msghdr msg;
			struct iovec io;

			printf("%s [%d:%d] In child process.\n",
				TAG, getpid(), getppid());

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
			ASSERT_EQ(flags, recv_buf.flags);
			printf("%s [%d:%d] child recv msg 1\n", TAG, getpid(), getppid());
			ASSERT_EQ(hb_mem_wait_consume_status(recv_buf.fd[0], 0, -1), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_import_graph_buf(&recv_buf, &out_buf), (int32_t)0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
			ASSERT_EQ(hb_mem_inc_graph_buf_consume_cnt(&out_buf), (int32_t)0);

			ret = sendmsg(sd[0], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] child send msg 2\n", TAG, getpid(), getppid());

			ret = recvmsg(sd[0], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] child recv msg 3\n", TAG, getpid(), getppid());
			ASSERT_EQ(hb_mem_dec_consume_cnt(out_buf.fd[0]), (int32_t)0);

			ret = sendmsg(sd[0], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] child send msg 4\n", TAG, getpid(), getppid());

			ret = recvmsg(sd[0], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] child recv msg 5\n", TAG, getpid(), getppid());
			ASSERT_EQ(hb_mem_free_buf(out_buf.fd[0]), 0);
			ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

			ret = sendmsg(sd[0], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] child send msg 6\n", TAG, getpid(), getppid());

			ASSERT_EQ(hb_mem_module_close(), 0);
			ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
			printf("%s [%d:%d] child quit\n", TAG, getpid(), getppid());
			close(sd[0]);

			exit(0);
		} else {
			hb_mem_graphic_buf_t in_buf = {0, };
			hb_mem_graphic_buf_t recv_buf = {0, };
			struct msghdr msg;
			struct iovec io;

			printf( "%s [%d:%d] In parent process.\n",
				TAG, getpid(), getppid());
			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &in_buf),
				(int32_t)0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

			close(sd[0]);
			memset(&msg, 0x00, sizeof(msg));
			msg.msg_name = NULL;
			msg.msg_namelen = 0;
			msg.msg_iov = &io;
			msg.msg_iovlen = 1;

			io.iov_base = &in_buf;
			io.iov_len = sizeof(in_buf);

			ret = sendmsg(sd[1], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] parent send msg 1\n", TAG, getpid(), getppid());

			io.iov_base = &recv_buf;
			io.iov_len = sizeof(recv_buf);
			ret = recvmsg(sd[1], &msg, 0);
			ASSERT_NE(ret, 0);
			ASSERT_EQ(flags, recv_buf.flags);
			printf("%s [%d:%d] parent recv msg 2\n", TAG, getpid(), getppid());

			io.iov_base = &in_buf;
			io.iov_len = sizeof(in_buf);
			ret = sendmsg(sd[1], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] parent send msg 3\n", TAG, getpid(), getppid());

			ASSERT_EQ(hb_mem_wait_consume_status(in_buf.fd[0], 0, 100000), (int32_t)0);

			io.iov_base = &recv_buf;
			io.iov_len = sizeof(recv_buf);
			ret = recvmsg(sd[1], &msg, 0);
			ASSERT_NE(ret, 0);
			ASSERT_EQ(flags, recv_buf.flags);
			printf("%s [%d:%d] parent recv msg 4\n", TAG, getpid(), getppid());

			ASSERT_EQ(hb_mem_free_buf(in_buf.fd[0]), 0);
			ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

			io.iov_base = &in_buf;
			io.iov_len = sizeof(in_buf);
			ret = sendmsg(sd[1], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] parent send msg 5\n", TAG, getpid(), getppid());

			io.iov_base = &recv_buf;
			io.iov_len = sizeof(recv_buf);
			ret = recvmsg(sd[1], &msg, 0);
			ASSERT_NE(ret, 0);
			ASSERT_EQ(flags, recv_buf.flags);
			printf("%s [%d:%d] parent recv msg 6\n", TAG, getpid(), getppid());

			ASSERT_EQ(hb_mem_module_close(), 0);
			printf("%s [%d:%d] parent quit\n", TAG, getpid(), getppid());
			waitpid(child, &status, 0);
			close(sd[1]);
		}
	}
}

TEST_F(MemFunctionTest, test_hb_mem_get_all_heap_info_function) {
	char sys_cmd[256];
	uint64_t size = 1024 * 64, read_size = 1024, j; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };
	uint8_t tmp = 55;
	int32_t ret = 0;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test dma heap type
	size = 1024 * 64; // 64k
	flags |= HB_MEM_USAGE_PRIV_HEAP_DMA;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	snprintf(sys_cmd, sizeof(sys_cmd),
		"cat /sys/kernel/debug/ion/heaps/all_heap_info | grep -w %d | grep -w %s", getpid(), "hbmemTest");
	printf("%s [%d:%ld] Do system command %s.\n", TAG, getpid(), gettid(), sys_cmd);
	ret = system(sys_cmd);
	printf("%s [%d:%ld] Result %d.\n", TAG, getpid(), gettid(), ret);
	ASSERT_EQ(ret, 0);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++)
		com_buf.virt_addr[j] = tmp;
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	// test carevout heap type
	size = 1024 * 64; // 64k
	flags |= HB_MEM_USAGE_PRIV_HEAP_RESERVED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	snprintf(sys_cmd, sizeof(sys_cmd),
		"cat /sys/kernel/debug/ion/heaps/all_heap_info | grep -w %d | grep -w %s", getpid(), "hbmemTest");
	printf("%s [%d:%ld] Do system command %s.\n", TAG, getpid(), gettid(), sys_cmd);
	ret = system(sys_cmd);
	printf("%s [%d:%ld] Result %d.\n", TAG, getpid(), gettid(), ret);
	ASSERT_EQ(ret, 0);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++)
		com_buf.virt_addr[j] = tmp;
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	// test sram heap type
#ifdef HOBOT_J6P
	size = 1024 * 64; // 64k
	flags |= HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	snprintf(sys_cmd, sizeof(sys_cmd),
		"cat /sys/kernel/debug/ion/heaps/all_heap_info | grep -w %d | grep -w %s", getpid(), "hbmemTest");
	printf("%s [%d:%ld] Do system command %s.\n", TAG, getpid(), gettid(), sys_cmd);
	ret = system(sys_cmd);
	printf("%s [%d:%ld] Result %d.\n", TAG, getpid(), gettid(), ret);
	ASSERT_EQ(ret, 0);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++)
		com_buf.virt_addr[j] = tmp;
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
#endif

	// test carevout 2 heap type
	size = 1024 * 64; // 64k
	flags |= HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	snprintf(sys_cmd, sizeof(sys_cmd),
		"cat /sys/kernel/debug/ion/heaps/all_heap_info | grep -w %d | grep -w %s", getpid(), "hbmemTest");
	printf("%s [%d:%ld] Do system command %s.\n", TAG, getpid(), gettid(), sys_cmd);
	ret = system(sys_cmd);
	printf("%s [%d:%ld] Result %d.\n", TAG, getpid(), gettid(), ret);
	ASSERT_EQ(ret, 0);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++)
		com_buf.virt_addr[j] = tmp;
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	// test default heap type
	size = 1024 * 64; // 64k
	flags |= HB_MEM_USAGE_PRIV_MASK;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
	compare_get_common_buf(&com_buf, &info);
	snprintf(sys_cmd, sizeof(sys_cmd),
		"cat /sys/kernel/debug/ion/heaps/all_heap_info | grep -w %d | grep -w %s", getpid(), "hbmemTest");
	printf("%s [%d:%ld] Do system command %s.\n", TAG, getpid(), gettid(), sys_cmd);
	ret = system(sys_cmd);
	printf("%s [%d:%ld] Result %d.\n", TAG, getpid(), gettid(), ret);
	ASSERT_EQ(ret, 0);
	ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
	if (com_buf.virt_addr == NULL) {
		return;
	}
	for (j = 0; j < read_size; j++)
		com_buf.virt_addr[j] = tmp;
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//Test for J6P
#ifdef HOBOT_J6P
TEST_F(MemFunctionTest, test_hb_mem_alloc_sg_sram_function) {
	uint32_t size = 512 * 1024;//512K
	int64_t flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	uint64_t phys_addr1, phys_addr2, phys_addr3, phys_addr4;
	hb_mem_common_buf_t com_buf1 = {0, };
	hb_mem_common_buf_t com_buf2 = {0, };
	hb_mem_common_buf_t com_buf3 = {0, };
	hb_mem_common_buf_t com_buf4 = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	//the two scatterlists both alloc from SRAM
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf1), 0);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf1.virt_addr, &phys_addr1), (int32_t)0);
	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	printf("the address of com_buf1 is %lx\n", phys_addr1);

	size = 1 * 1024 * 1024;	//1M
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf2), 0);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf2.virt_addr, &phys_addr2), (int32_t)0);
	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	printf("the address of com_buf2 is %lx\n", phys_addr2);

	ASSERT_EQ(hb_mem_free_buf(com_buf1.fd), 0);
	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf3), 0);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf3.virt_addr, &phys_addr3), (int32_t)0);
	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	printf("the address of com_buf3 is %lx\n", phys_addr3);

	//one of the two scatterlists alloc from sram, another alloc from other heap;
	size = 2 * 1024 *1024;	//2M
	ASSERT_EQ(hb_mem_free_buf(com_buf2.fd), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf4), 0);
	ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf3.virt_addr, &phys_addr4), (int32_t)0);
	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	printf("the address of com_buf1 is %lx\n", phys_addr4);

	ASSERT_EQ(hb_mem_free_buf(com_buf3.fd), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf4.fd), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//the sram reserved memory is 0
	size = 2 * 1024 *1024;	//2M
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf1), 0);
	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_NE(hb_mem_alloc_com_buf(size, flags, &com_buf2), 0);
	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_free_buf(com_buf1.fd), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_sram_limit_resize_function) {
	//limit sram heap resize test case
	uint32_t size = 64 * 1024;//4K
	uint32_t resize;
	int64_t flags = HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT;
	hb_mem_common_buf_t com_buf1 = {0, };
	hb_mem_common_buf_t com_buf2 = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	//the resize size is 0
	resize = 0;
	ASSERT_EQ(do_resize_command("sram_limit_size", resize), 0);

	//the resize size is over size
	resize = 260;
	ASSERT_EQ(do_resize_command("sram_limit_size", resize), 0);

	//the resize size is same
	resize = 256;
	ASSERT_EQ(do_resize_command("sram_limit_size", resize), 0);

	//resize the limit sram heap before alloc
	resize = 257;
	ASSERT_NE(do_resize_command("sram_limit_size", resize), 0);

	//resize the limit sram heap when limit sram heap in use
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf1), 0);
	resize = 256;
	ASSERT_EQ(do_resize_command("sram_limit_size", resize), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf1.fd), 0);

	//resize the limit sram heap when sram heap in use
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf1), 0);
	resize = 256;
	ASSERT_EQ(do_resize_command("sram_limit_size", resize), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf1.fd), 0);

	//resize the limit sram heap when limit sram heap and sram heap both in use
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf1), 0);
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf2), 0);
	resize = 256;
	ASSERT_EQ(do_resize_command("sram_limit_size", resize), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf1.fd), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf2.fd), 0);

	//alloc after resize the limit sram heap
	resize = 256;
	ASSERT_NE(do_resize_command("sram_limit_size", resize), 0);
	flags = HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf2), 0);
	ASSERT_EQ(hb_mem_free_buf(com_buf1.fd), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
}
#endif

TEST_F(MemFunctionTest, test_hbmem_dmacpy_without_invalid_clean_function) {
	uint32_t size = 1024 * 64, i; // 64k
	uint64_t flags = BACKEND_ION_CMA;
	const char * lable = NULL;
	hbmem_addr_t dst_vaddr, src_vaddr;
	uint8_t *tmp_vaddr;
	uint8_t value = 0x55;

	size = 1024 * 1024 * 1;
	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	dst_vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(dst_vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *)dst_vaddr;
	for (i = 0; i < size; i++) {
		tmp_vaddr[i] = 0;
	}

	flags = BACKEND_TYPE(BACKEND_ION_CMA) | MEM_CACHEABLE;
	src_vaddr = hbmem_alloc(size, flags, lable);
	ASSERT_NE(src_vaddr, 0ULL);
	ASSERT_EQ(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
	tmp_vaddr = (uint8_t *)src_vaddr;
	for (i = 0; i < size; i++) {
		tmp_vaddr[i] = value;
	}
	//hbmem_cache_clean(src_vaddr, size);

	ASSERT_EQ(hbmem_dmacpy(dst_vaddr, src_vaddr, size), 0);
	//hbmem_cache_invalid(dst_vaddr, size);
	tmp_vaddr = (uint8_t *)dst_vaddr;
	for (i = 0; i < size; i++) {
		ASSERT_EQ(tmp_vaddr[i], value);
	}

	hbmem_free(src_vaddr);
	hbmem_free(dst_vaddr);
	ASSERT_NE(do_sys_command(hbmem_convert_flags(flags) & HB_MEM_USAGE_PRIV_MASK), 0);
}

/**********************************************************************************************************************
***********************************************************************************************************************
***********************************************************************************************************************/
//graphic buffer group test
TEST_F(MemFunctionTest, test_hb_mem_alloc_graph_buf_group_heap_flag_function) {
	uint64_t read_size = 1024, j;
	uint8_t tmp = 55;
	hb_mem_graphic_buf_group_t graph_buf = {0, };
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
			flags[i] = HB_MEM_USAGE_PRIV_HEAP_DMA | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;;
			stride[i] = 0;
			vstride[i] = 0;
		}
	}
	printf("%s Allocate from dma.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			for (j = 0; j < read_size; j++)
				graph_buf.graph_group[i].virt_addr[0][j] = tmp;
		}
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);

	// test Carveout heap type
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			flags[i] = HB_MEM_USAGE_PRIV_HEAP_RESERVED | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;;
		}
	}
	printf("%s Allocate from reserved.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			for (j = 0; j < read_size; j++)
				graph_buf.graph_group[i].virt_addr[0][j] = tmp;
		}
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);

	// test heap type
#ifdef HOBOT_J6P
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			flags[i] = HB_MEM_USAGE_PRIV_HEAP_SRAM | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;;
		}
	}
	printf("%s Allocate from sram.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			ASSERT_NE((uint64_t)graph_buf.graph_group[i].virt_addr[0], 0UL);
			if (graph_buf.graph_group[i].virt_addr[0] == NULL) {
				return;
			}
			for (j = 0; j < read_size; j++)
				graph_buf.graph_group[i].virt_addr[0][j] = tmp;
		}
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
#endif

	// test heap type
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			flags[i] = HB_MEM_USAGE_PRIV_MASK | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;;
		}
	}
	printf("%s Allocate from none.\n", TAG);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			for (j = 0; j < read_size; j++)
				graph_buf.graph_group[i].virt_addr[0][j] = tmp;
		}
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_alloc_graph_buf_group_initialized_flag_function) {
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
}

TEST_F(MemFunctionTest, test_hb_mem_alloc_graph_buf_group_cache_flag_function) {
	uint64_t read_size = 1024, j;
	uint8_t tmp = 55;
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
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				for (j = 0; j < read_size; j++)
					graph_buf.graph_group[m].virt_addr[0][j] = tmp;
			}
		}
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
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				for (j = 0; j < read_size; j++)
					graph_buf.graph_group[m].virt_addr[0][j] = tmp;
			}
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_alloc_graph_buf_group_read_write_flag_function) {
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
}

TEST_F(MemFunctionTest, test_hb_mem_alloc_graph_buf_group_hw_flag_function) {
	uint64_t read_size = 1024, k;
	uint8_t tmp = 55;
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
			for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
				if (bitmap & (1u << m)) {
					for (k = 0; k < read_size; k++)
						graph_buf.graph_group[m].virt_addr[0][k] = tmp;
				}
			}
			ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
		}
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_alloc_graph_group_com_buf_format_function) {
	uint64_t read_size = 1024, k;
	uint8_t tmp = 55;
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
			flags[m] = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			stride[m] = 0;
			vstride[m] = 0;
		}
	}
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
				for (k = 0; k < read_size; k++)
					graph_buf.graph_group[m].virt_addr[0][k] = tmp;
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
				for (k = 0; k < read_size; k++)
					graph_buf.graph_group[m].virt_addr[0][k] = tmp;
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
				for (k = 0; k < read_size; k++)
					graph_buf.graph_group[m].virt_addr[0][k] = tmp;
				printf("%s Get planes %d size %lu for format %d.\n",
					TAG, planes, size, input_format);
			}
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_alloc_graph_group_com_buf_contiguous_flag_function) {
	uint64_t read_size = 1024, j;
	uint8_t tmp = 55;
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
				flags[m] = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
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
				for (j = 0; j < read_size; j++)
					graph_buf.graph_group[m].virt_addr[0][j] = tmp;
				printf("%s Get planes %d luma size %lu, chroma size %lu for format %d stride %d vstride %d.\n",
					TAG, planes, luma_size, chroma_size, format[m], stride[m], vstride[m]);
			}
		}
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_alloc_graph_buf_group_bitmap_function) {
	uint64_t read_size = 1024, j;
	uint8_t tmp = 55;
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
				flags[m] = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
				stride[m] = 0;
				vstride[m] = 0;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				printf("bitmap is %x\n", bitmap);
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
					ASSERT_NE(graph_buf.graph_group[m].virt_addr[i], (uint8_t *)0);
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
				for (j = 0; j < read_size; j++)
					graph_buf.graph_group[m].virt_addr[0][j] = tmp;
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
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_inc_graph_buf_group_consume_cnt_internal_thread_function) {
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
	ASSERT_EQ(hb_mem_dec_consume_cnt_with_vaddr((uint64_t)out_buf.graph_group[0].virt_addr[0]), (int32_t)0);

	//1.4 test after free import buffer
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.graph_group[0].fd[0]), 0);
	ASSERT_NE(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);

	//1.5 test after module close
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_get_graphic_buf_group_function) {
	hb_mem_graphic_buf_t graph_buf = {0, };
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
	ASSERT_EQ(hb_mem_module_open(), 0);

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
				ASSERT_EQ(do_sys_command(flags[i] & HB_MEM_USAGE_PRIV_MASK), 0);
			}
		}
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_get_graph_buf_group_with_vaddr_function) {
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_common_buf_t com_info = {0, };
	hb_mem_graphic_buf_group_t graph_buf_group = {0, };
	hb_mem_graphic_buf_group_t info = {0, };
	int32_t planes, i;
	size_t luma_size, chroma_size, total_size;
	uint64_t tmp_vaddr;
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	// test before open
	ASSERT_EQ(hb_mem_module_open(), 0);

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

			for (int j = 0; j < graph_buf_group.graph_group[i].plane_cnt; j++) {
				tmp_vaddr = (uint64_t)graph_buf_group.graph_group[i].virt_addr[j] + graph_buf_group.graph_group[i].size[j]/2;
				ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr(tmp_vaddr, &info), 0);
				ASSERT_EQ(info.graph_group[i].offset[j], tmp_vaddr - (uint64_t)graph_buf_group.graph_group[i].virt_addr[j]);
				ASSERT_EQ(do_sys_command(flags[i] & HB_MEM_USAGE_PRIV_MASK), 0);
			}
		}
	}
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((int64_t)graph_buf_group.graph_group[0].virt_addr[0]), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_import_graph_buf_group_internal_thread_function) {
	uint8_t tmp = 0x55;
	uint64_t read_size = 1024, k;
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
				for (k = 0; k < read_size; k++)
					in_buf.graph_group[i].virt_addr[0][k] = tmp;
			}
		}

		ASSERT_EQ(hb_mem_get_graph_buf_group(in_buf.graph_group[0].fd[0], &in_info), 0);
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);

		// test import operation
		ASSERT_EQ(hb_mem_import_graph_buf_group(&in_buf, &out_buf), (int32_t)0);
		compare_import_graphic_buf_group(&in_buf, &out_buf);
		printf("hb_mem_import_graph_buf_group test done\n");
		for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
			if (bitmap & (1u << i)) {
				for (k = 0; k < read_size; k++)
					out_buf.graph_group[i].virt_addr[0][k] = tmp;
			}
		}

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
				for (k = 0; k < read_size; k++)
					in_buf.graph_group[i].virt_addr[0][k] = tmp;

				ASSERT_EQ(do_sys_command(flags[i] & HB_MEM_USAGE_PRIV_MASK), 0);
				printf("%s [%d:%ld] Import first.\n", TAG, getpid(), gettid());
				in_buf.graph_group[i].offset[0] = in_buf.graph_group[i].size[0]/2;
				in_buf.graph_group[i].offset[1] = in_buf.graph_group[i].size[1]/2;
				in_buf.graph_group[i].offset[2] = in_buf.graph_group[i].size[2]/2;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&in_buf, &out_buf), (int32_t)0);
				compare_import_graphic_buf_group(&in_buf, &out_buf);
				for (k = 0; k < read_size; k++)
					out_buf.graph_group[i].virt_addr[0][k] = tmp;

				printf("%s [%d:%ld] Import Second.\n", TAG, getpid(), gettid());
				in_buf.graph_group[i].offset[0] = in_buf.graph_group[i].size[0]/3;
				in_buf.graph_group[i].offset[1] = in_buf.graph_group[i].size[1]/3;
				in_buf.graph_group[i].offset[2] = in_buf.graph_group[i].size[2]/3;
				ASSERT_EQ(hb_mem_import_graph_buf_group(&in_buf, &out_buf2), (int32_t)0);
				compare_import_graphic_buf_group(&in_buf, &out_buf2);
				for (k = 0; k < read_size; k++)
					out_buf2.graph_group[i].virt_addr[0][k] = tmp;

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
				for (k = 0; k < read_size; k++)
					in_buf.graph_group[i].virt_addr[0][k] = tmp;

			}
		}
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		printf("%s [%d:%ld] Import first.\n", TAG, getpid(), gettid());

		ASSERT_EQ(hb_mem_import_graph_buf_group(&in_buf, &out_buf), (int32_t)0);
		compare_import_graphic_buf_group(&in_buf, &out_buf);
		for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
			if (bitmap & (1u << i)) {
				for (k = 0; k < read_size; k++)
					out_buf.graph_group[i].virt_addr[0][k] = tmp;
			}
		}
		printf("%s [%d:%ld] Import Second.\n", TAG, getpid(), gettid());
		ASSERT_EQ(hb_mem_import_graph_buf_group(&out_buf, &out_buf2), (int32_t)0);
		compare_import_graphic_buf_group(&out_buf, &out_buf2);
		for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
			if (bitmap & (1u << i)) {
				for (k = 0; k < read_size; k++)
					out_buf2.graph_group[i].virt_addr[0][k] = tmp;
			}
		}

		ASSERT_EQ(hb_mem_free_buf(out_buf2.graph_group[0].fd[0]), 0);
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(out_buf.graph_group[0].fd[0]), 0);
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(in_buf.graph_group[0].fd[0]), 0);
		ASSERT_NE(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);


		ASSERT_EQ(hb_mem_module_close(), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	}
}

static void do_import_graph_buf_group_thread_1(void *arg)
{
	MemShareTestContext *ctx = (MemShareTestContext *)arg;
	hb_mem_graphic_buf_group_t out_buf = {0, };
	hb_mem_graphic_buf_group_t out_info = {0, };
	uint8_t tmp = 0x55, tmp2 = 0xAA;
	uint64_t read_size = 1024, j;
	int32_t i, m;
	uint32_t bitmap;

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test import operation
	bitmap = ctx->graph_group.bit_map;
	ASSERT_EQ(hb_mem_import_graph_buf_group(&ctx->graph_group, &out_buf), (int32_t)0);
	compare_import_graphic_buf_group(&ctx->graph_group, &out_buf);
	ASSERT_EQ(do_sys_command(ctx->graph_group.graph_group[0].flags & HB_MEM_USAGE_PRIV_MASK), 0);
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			for (i = 0; i < out_buf.graph_group[m].plane_cnt; i++) {
				for (j = 0; j < read_size; j++) {
					ASSERT_EQ(out_buf.graph_group[m].virt_addr[i][j], tmp);
				}
			}
		}
	}
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			for (i = 0; i < out_buf.graph_group[m].plane_cnt; i++) {
				for (j = 0; j < read_size; j++) {
					out_buf.graph_group[m].virt_addr[i][j] = tmp2;
				}
			}
		}
	}
	ASSERT_EQ(hb_mem_free_buf(out_buf.graph_group[0].fd[0]), 0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(out_buf.graph_group[0].fd[0], &out_info), (int32_t)0);
	ASSERT_EQ(do_sys_command(ctx->graph_group.graph_group[0].flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);

	ctx->quit = 1;
	printf("%s [%d:%ld] thread quits.\n", TAG, getpid(), gettid());
}

TEST_F(MemFunctionTest, test_hb_mem_import_graph_buf_group_thread_function) {
	int32_t input_format = MEM_PIX_FMT_NV12, i, m;
	hb_mem_graphic_buf_group_t in_info = {0, };
	pthread_t thread_id;
	MemShareTestContext *ctx;
	void* retVal;
	uint64_t read_size = 1024, j;
	uint8_t tmp = 0x55, tmp2 = 0xAA;
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	ctx = (MemShareTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);

	printf("%s [%d:%ld] Start test case 1.\n", TAG, getpid(), gettid());
	for (input_format = MEM_PIX_FMT_RGB565; input_format <= MEM_PIX_FMT_RAW24; input_format++) {
		memset(ctx, 0x00, sizeof(*ctx));
		printf("%s [%d:%ld] Start Test format %d scenario 1.\n", TAG, getpid(), gettid(), input_format);
		ASSERT_EQ(hb_mem_module_open(), 0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				w[m] = 1280;
				h[m] = 720;
				format[m] = input_format;
				flags[m] = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
				stride[m] = 0;
				vstride[m] = 0;
			}
		}
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &ctx->graph_group, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(ctx->graph_group.graph_group[0].fd[0], &in_info), (int32_t)0);
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				for (i = 0; i < ctx->graph_group.graph_group[m].plane_cnt; i++) {
					for (j = 0; j < read_size; j++) {
						ctx->graph_group.graph_group[m].virt_addr[i][j] = tmp;
					}
				}
			}
		}

		pthread_create(&thread_id, NULL, (void* (*)(void*))do_import_graph_buf_group_thread_1, ctx);

		while (ctx->quit == 0) {
			usleep(10); // 1s
		}

		for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
			if (bitmap & (1u << m)) {
				for (i = 0; i < ctx->graph_group.graph_group[m].plane_cnt; i++) {
					for (j = 0; j < read_size; j++) {
						ASSERT_EQ(ctx->graph_group.graph_group[m].virt_addr[i][j], tmp2);
					}
				}
			}
		}
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(ctx->graph_group.graph_group[0].fd[0]), 0);
		ASSERT_NE(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);

		ASSERT_EQ(hb_mem_module_close(), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

		pthread_join(thread_id, &retVal);
		printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
	}
	free(ctx);
}

TEST_F(MemFunctionTest, test_hb_mem_import_graph_buf_group_fork_function) {
	int32_t ret;
	pid_t child;
	int32_t input_format = MEM_PIX_FMT_NV12, i;
	hb_mem_graphic_buf_group_t in_info = {0, };
	int32_t sd[2];
	int32_t status, m;
	uint64_t read_size = 1024, j;
	uint8_t tmp = 0x55, tmp2 = 0xAA;
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			w[m] = 1280;
			h[m] = 720;
			flags[m] = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			stride[m] = 0;
			vstride[m] = 0;
		}
	}

	for (input_format = MEM_PIX_FMT_RGB565; input_format <= MEM_PIX_FMT_RGB565; input_format++) {
		printf("%s [%d:%d] Start Test format %d scenario 1.\n", TAG, getpid(), getppid(), input_format);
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

			printf("%s [%d:%d] In child process.\n",
				TAG, getpid(), getppid());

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
			ASSERT_EQ(flags[0], recv_buf.graph_group[0].flags);
			printf("%s [%d:%d] child recv msg 1\n", TAG, getpid(), getppid());

			ASSERT_EQ(hb_mem_import_graph_buf_group(&recv_buf, &out_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_import_graph_buf_group(&recv_buf, &out_buf), (int32_t)0);
			//compare_import_graphic_buf(&recv_buf, &out_buf, out_buf.plane_cnt);
			ASSERT_EQ(recv_buf.group_id, out_buf.group_id);
			ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
			for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
				if (bitmap & (1u << m)) {
					for (i = 0; i < out_buf.graph_group[m].plane_cnt; i++) {
						for (j = 0; j < read_size; j++) {
							ASSERT_EQ(out_buf.graph_group[m].virt_addr[i][j], tmp);
						}
					}
				}
			}
			for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
				if (bitmap & (1u << m)) {
					for (i = 0; i < out_buf.graph_group[m].plane_cnt; i++) {
						for (j = 0; j < read_size; j++) {
							out_buf.graph_group[m].virt_addr[i][j] = tmp2;
						}
					}
				}
			}

			ret = sendmsg(sd[0], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] child send msg 2\n", TAG, getpid(), getppid());

			ret = recvmsg(sd[0], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] child recv msg 3\n", TAG, getpid(), getppid());
			ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);

			ASSERT_EQ(hb_mem_free_buf(out_buf.graph_group[0].fd[0]), 0);
			ASSERT_NE(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);

			ASSERT_EQ(hb_mem_module_close(), 0);
			ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
			printf("%s [%d:%d] child quit\n", TAG, getpid(), getppid());
			close(sd[0]);

			exit(0);
		} else {
			hb_mem_graphic_buf_group_t in_buf = {0, };
			hb_mem_graphic_buf_group_t recv_buf = {0, };
			struct msghdr msg;
			struct iovec io;

			printf( "%s [%d:%d] In parent process.\n",
				TAG, getpid(), getppid());
			close(sd[0]);

			ASSERT_EQ(hb_mem_module_open(), 0);
			for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
				if (bitmap & (1u << m)) {
					format[m] = input_format;
				}
			}
			ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &in_buf, bitmap),
				(int32_t)0);
			ASSERT_EQ(hb_mem_get_graph_buf_group(in_buf.graph_group[0].fd[0], &in_info), (int32_t)0);
			ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
			for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
				if (bitmap & (1u << m)) {
					for (i = 0; i < in_info.graph_group[m].plane_cnt; i++) {
						for (j = 0; j < read_size; j++) {
							in_info.graph_group[m].virt_addr[i][j] = tmp;
						}
					}
				}
			}

			memset(&msg, 0x00, sizeof(msg));
			msg.msg_name = NULL;
			msg.msg_namelen = 0;
			msg.msg_iov = &io;
			msg.msg_iovlen = 1;

			io.iov_base = &in_buf;
			io.iov_len = sizeof(in_buf);

			ret = sendmsg(sd[1], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] parent send msg 1\n", TAG, getpid(), getppid());

			io.iov_base = &recv_buf;
			io.iov_len = sizeof(recv_buf);
			ret = recvmsg(sd[1], &msg, 0);
			printf("%s [%d:%d] parent recv msg 2\n", TAG, getpid(), getppid());

			for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
				if (bitmap & (1u << m)) {
					for (i = 0; i < in_info.graph_group[m].plane_cnt; i++) {
						for (j = 0; j < read_size; j++) {
							ASSERT_EQ(in_info.graph_group[m].virt_addr[i][j], tmp2);
						}
					}
				}
			}

			ASSERT_EQ(hb_mem_free_buf(in_buf.graph_group[0].fd[0]), 0);
			ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);

			io.iov_base = &in_buf;
			io.iov_len = sizeof(in_buf);
			ret = sendmsg(sd[1], &msg, 0);
			ASSERT_NE(ret, 0);
			printf("%s [%d:%d] parent send msg 3\n", TAG, getpid(), getppid());

			ASSERT_EQ(hb_mem_module_close(), 0);
			printf("%s [%d:%d] parent quit\n", TAG, getpid(), getppid());
			waitpid(child, &status, 0);
			close(sd[1]);
		}
	}
}

TEST_F(MemFunctionTest, test_hb_mem_get_buf_and_type_with_vaddr_function) {
	int32_t w_g = 1280, h_g = 720, format_g = MEM_PIX_FMT_NV12, stride_g = 0, vstride_g = 0;
	int64_t flags_g = HB_MEM_USAGE_CPU_READ_NEVER;
	uint64_t size = 1024 * 64; // 4k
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

	ASSERT_EQ(hb_mem_module_open(), 0);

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
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags_g & HB_MEM_USAGE_PRIV_MASK), 0);

	// test contiguous graph informations
	flags_g = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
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
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(flags_g & HB_MEM_USAGE_PRIV_MASK), 0);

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

	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(flags_g & HB_MEM_USAGE_PRIV_MASK), 0);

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
			}
		}
	}
	ASSERT_EQ(hb_mem_free_buf(graph_group.graph_group[0].fd[0]), 0);
	ASSERT_NE(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);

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
			}
		}
	}
	ASSERT_EQ(hb_mem_free_buf(graph_group.graph_group[0].fd[0]), 0);
	ASSERT_NE(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_inc_user_consume_cnt_function) {
	int32_t w_g = 1280, h_g = 720, format_g = MEM_PIX_FMT_NV12, stride_g = 0, vstride_g = 0;
	uint64_t size = 1024 * 64, alloc_size = 1024 * 64; // 4k
	int64_t flags_g = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t i, m;
	uint32_t num = 10;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_group_t graph_group = {0, };
	hb_mem_pool_t pool = {0, };
	hb_mem_share_pool_t share_pool = {0, };
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	//test for com buffer
	printf("test for common buffer\n");
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags_g, &com_buf), 0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(com_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(com_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test for graph buffer
	printf("test for graphic buffer\n");
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w_g, h_g, format_g, flags_g, stride_g, vstride_g, &graph_buf),
		(int32_t)0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_inc_user_consume_cnt(graph_buf.fd[i]), (int32_t)0);
		ASSERT_EQ(hb_mem_dec_user_consume_cnt(graph_buf.fd[i]), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), (int32_t)0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test for graph buffer group
	printf("test for graphic buffer group\n");
	ASSERT_EQ(hb_mem_module_open(), 0);
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			w[m] = w_g;
			h[m] = h_g;
			format[m] = format_g;
			flags[m] = flags_g;
			stride[m] = stride_g;
			vstride[m] = vstride_g;
		}
	}
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_group, bitmap),
		(int32_t)0);
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			for (i = 0; i < graph_group.graph_group[m].plane_cnt; i++) {
				ASSERT_EQ(hb_mem_inc_user_consume_cnt(graph_group.graph_group[m].fd[i]), (int32_t)HB_MEM_ERR_INVALID_FD);
				ASSERT_EQ(hb_mem_dec_user_consume_cnt(graph_group.graph_group[m].fd[i]), (int32_t)HB_MEM_ERR_INVALID_FD);
			}
		}
	}
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			ASSERT_EQ(hb_mem_free_buf(graph_group.graph_group[m].fd[0]), (int32_t)0);
			break;
		}
	}
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test for pool buffer
	printf("test for pool buffer\n");
	ASSERT_EQ(hb_mem_module_open(), 0);
	size = 4 * 1024 * 1024;
	ASSERT_EQ(hb_mem_pool_create(size, flags_g, &pool), (int32_t)0);
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &com_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(com_buf.fd), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test for share pool buffer
	printf("test for share pool buffer\n");
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags_g, &share_pool), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(share_pool.fd, &com_buf), 0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(com_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(com_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(share_pool.fd), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_dec_user_consume_cnt_function) {
	int32_t w_g = 1280, h_g = 720, format_g = MEM_PIX_FMT_NV12, stride_g = 0, vstride_g = 0;
	uint64_t size = 1024 * 64, alloc_size = 1024 * 64; // 4k
	int64_t flags_g = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t i, m;
	uint32_t num = 10;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_group_t graph_group = {0, };
	hb_mem_pool_t pool = {0, };
	hb_mem_share_pool_t share_pool = {0, };
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	//test for com buffer
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags_g, &com_buf), 0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(com_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(com_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), (int32_t)0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test for graph buffer
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w_g, h_g, format_g, flags_g, stride_g, vstride_g, &graph_buf),
		(int32_t)0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_inc_user_consume_cnt(graph_buf.fd[i]), (int32_t)0);
		ASSERT_EQ(hb_mem_dec_user_consume_cnt(graph_buf.fd[i]), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), (int32_t)0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test for graph buffer group
	ASSERT_EQ(hb_mem_module_open(), 0);
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			w[m] = w_g;
			h[m] = h_g;
			format[m] = format_g;
			flags[m] = flags_g;
			stride[m] = stride_g;
			vstride[m] = vstride_g;
		}
	}
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_group, bitmap),
		(int32_t)0);
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			for (i = 0; i < graph_group.graph_group[m].plane_cnt; i++) {
				ASSERT_EQ(hb_mem_inc_user_consume_cnt(graph_group.graph_group[m].fd[i]), (int32_t)HB_MEM_ERR_INVALID_FD);
				ASSERT_EQ(hb_mem_dec_user_consume_cnt(graph_group.graph_group[m].fd[i]), (int32_t)HB_MEM_ERR_INVALID_FD);
			}
		}
	}
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			ASSERT_EQ(hb_mem_free_buf(graph_group.graph_group[m].fd[0]), (int32_t)0);
			break;
		}
	}
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test for pool buffer
	ASSERT_EQ(hb_mem_module_open(), 0);
	size = 4 * 1024 * 1024;
	ASSERT_EQ(hb_mem_pool_create(size, flags_g, &pool), (int32_t)0);
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &com_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(com_buf.fd), (int32_t)HB_MEM_ERR_INVALID_FD);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test for share pool buffer
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags_g, &share_pool), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(share_pool.fd, &com_buf), 0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(com_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(com_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(share_pool.fd), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_inc_user_consume_cnt_with_vaddr_function) {
	int32_t w_g = 1280, h_g = 720, format_g = MEM_PIX_FMT_NV12, stride_g = 0, vstride_g = 0;
	uint64_t size = 1024 * 64, alloc_size = 1024 * 64; // 4k
	int64_t flags_g = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t i, m;
	uint32_t num = 10;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_group_t graph_group = {0, };
	hb_mem_pool_t pool = {0, };
	hb_mem_share_pool_t share_pool = {0, };
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	//test for com buffer
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags_g, &com_buf), 0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)com_buf.virt_addr), (int32_t)0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test for graph buffer
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w_g, h_g, format_g, flags_g, stride_g, vstride_g, &graph_buf),
		(int32_t)0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)graph_buf.virt_addr[i]), (int32_t)0);
		ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)graph_buf.virt_addr[i]), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0]), (int32_t)0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test for graph buffer group
	ASSERT_EQ(hb_mem_module_open(), 0);
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			w[m] = w_g;
			h[m] = h_g;
			format[m] = format_g;
			flags[m] = flags_g;
			stride[m] = stride_g;
			vstride[m] = vstride_g;
		}
	}
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_group, bitmap),
		(int32_t)0);
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			for (i = 0; i < graph_group.graph_group[m].plane_cnt; i++) {
				ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i]), (int32_t)HB_MEM_ERR_INVALID_VADDR);
				ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i]), (int32_t)HB_MEM_ERR_INVALID_VADDR);
			}
		}
	}
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[0]), (int32_t)0);
			break;
		}
	}
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test for pool buffer
	ASSERT_EQ(hb_mem_module_open(), 0);
	size = 4 * 1024 * 1024;
	ASSERT_EQ(hb_mem_pool_create(size, flags_g, &pool), (int32_t)0);
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &com_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test for share pool buffer
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags_g, &share_pool), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(share_pool.fd, &com_buf), 0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(share_pool.fd), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_dec_user_consume_cnt_with_vaddr_function) {
	int32_t w_g = 1280, h_g = 720, format_g = MEM_PIX_FMT_NV12, stride_g = 0, vstride_g = 0;
	uint64_t size = 1024 * 64, alloc_size = 1024 * 64; // 4k
	int64_t flags_g = HB_MEM_USAGE_CPU_READ_NEVER;
	int32_t i, m;
	uint32_t num = 10;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_group_t graph_group = {0, };
	hb_mem_pool_t pool = {0, };
	hb_mem_share_pool_t share_pool = {0, };
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	//test for com buffer
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags_g, &com_buf), 0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)com_buf.virt_addr), (int32_t)0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test for graph buffer
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w_g, h_g, format_g, flags_g, stride_g, vstride_g, &graph_buf),
		(int32_t)0);
	for (i = 0; i < graph_buf.plane_cnt; i++) {
		ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)graph_buf.virt_addr[i]), (int32_t)0);
		ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)graph_buf.virt_addr[i]), (int32_t)0);
	}
	ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0]), (int32_t)0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test for graph buffer group
	ASSERT_EQ(hb_mem_module_open(), 0);
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			w[m] = w_g;
			h[m] = h_g;
			format[m] = format_g;
			flags[m] = flags_g;
			stride[m] = stride_g;
			vstride[m] = vstride_g;
		}
	}
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_group, bitmap),
		(int32_t)0);
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			for (i = 0; i < graph_group.graph_group[m].plane_cnt; i++) {
				ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i]), (int32_t)HB_MEM_ERR_INVALID_VADDR);
				ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[i]), (int32_t)HB_MEM_ERR_INVALID_VADDR);
			}
		}
	}
	for (m = 0; m < HB_MEM_MAXIMUM_GRAPH_BUF; m++) {
		if (bitmap & (1u << m)) {
			ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_group.graph_group[m].virt_addr[0]), (int32_t)0);
			break;
		}
	}
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test for pool buffer
	ASSERT_EQ(hb_mem_module_open(), 0);
	size = 4 * 1024 * 1024;
	ASSERT_EQ(hb_mem_pool_create(size, flags_g, &pool), (int32_t)0);
	ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &com_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), (int32_t)HB_MEM_ERR_INVALID_VADDR);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	//test for share pool buffer
	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags_g, &share_pool), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(share_pool.fd, &com_buf), 0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
	ASSERT_EQ(hb_mem_share_pool_destroy(share_pool.fd), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemFunctionTest, test_hb_mem_alloc_initialized_size_over_4G) {
	uint64_t size = 5UL * 1024UL * 1024UL * 1024UL;
	uint64_t size_test = 4UL * 1024UL * 1024UL;
	uint64_t i = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	uint8_t value = 0x55;

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	for (i = 0; i < size_test; i++) {
		com_buf.virt_addr[i] = value;
	}
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	flags |= HB_MEM_USAGE_MAP_INITIALIZED;
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	for (i = 0; i < size; i++) {
		EXPECT_EQ(com_buf.virt_addr[i], 0);
	}
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

}  // namespace test
}  // namespace memAllocator
