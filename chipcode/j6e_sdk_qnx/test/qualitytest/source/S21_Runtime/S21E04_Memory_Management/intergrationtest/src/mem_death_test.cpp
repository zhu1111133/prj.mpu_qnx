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

#define TAG "[MemDeathTest]"

#define QUEUE_ITEM_CNT 5
#define BACKEND_TYPE_RAW(backend)	(((uint64_t)backend >> 24) & 0xFFu)
#define ENV_HBMEM_CACHEABLE "HBMEM_CACHEABLE"

using namespace ::testing;

namespace memDeath {
namespace test {

typedef struct MemDeathTestContext {
} MemDeathTestContext;

class MemDeathTest:public testing::Test {
protected:
static void SetUpTestCase() {
    std::cout<<"Setup MemDeathTest test case"<<std::endl;
}

static void TearDownTestCase() {
    std::cout<<"Tear down MemDeathTest test case"<<std::endl;
}

virtual void SetUp() {
}

virtual void TearDown()
{
}

public:
	int32_t idx;

};

static void read_test(uint8_t *addr)
{
	uint8_t value;

	value = *addr;

	printf("%s [%d:%d] value %d.\n",
		TAG, getpid(), getppid(), value);
}

static void write_test(uint8_t *addr, uint32_t tmp)
{
	*addr = tmp;
}

TEST(MemDeathTest, test_hb_mem_alloc_com_buf_read_write_flag_death_test) {
	uint64_t i, size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };
	uint8_t tmp;

	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);
		flags = avail_heap_flag[i];
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		tmp = 55;
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		ASSERT_EXIT(read_test(com_buf.virt_addr), testing::KilledBySignal(SIGSEGV), "");
		ASSERT_EXIT(write_test(com_buf.virt_addr, tmp), testing::KilledBySignal(SIGSEGV), "");
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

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
		ASSERT_EXIT(write_test(com_buf.virt_addr, tmp), testing::KilledBySignal(SIGSEGV), "");
		printf("%s Read value %d after write.\n", TAG, com_buf.virt_addr[0]);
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
		flags = avail_heap_flag[i];
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		tmp = 55;
		ASSERT_EXIT(read_test(com_buf.virt_addr), testing::KilledBySignal(SIGSEGV), "");
		ASSERT_EXIT(write_test(com_buf.virt_addr, tmp), testing::KilledBySignal(SIGSEGV), "");
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);

		// test read flag
		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN;
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		tmp = 55;
		ASSERT_EXIT(write_test(com_buf.virt_addr, tmp), testing::KilledBySignal(SIGSEGV), "");
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	// test after close
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_MODULE_NOT_FOUND);
}

TEST(MemDeathTest, test_hb_mem_alloc_graph_buf_read_write_flag_death_test) {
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
		flags = avail_heap_flag[i];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		for (j = 0; j < graph_buf.plane_cnt; j++) {
			ASSERT_NE((uint64_t)graph_buf.virt_addr[j], 0UL);
			if (graph_buf.virt_addr[j] == NULL) {
				return;
			}
			ASSERT_EXIT(read_test(graph_buf.virt_addr[j]), testing::KilledBySignal(SIGSEGV), "");
			ASSERT_EXIT(write_test(graph_buf.virt_addr[j], tmp), testing::KilledBySignal(SIGSEGV), "");
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

                flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN;
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		for (j = 0; j < graph_buf.plane_cnt; j++) {
			ASSERT_NE((uint64_t)graph_buf.virt_addr[j], 0UL);
			if (graph_buf.virt_addr[j] == NULL) {
				return;
			}
			ASSERT_EXIT(write_test(graph_buf.virt_addr[j], tmp), testing::KilledBySignal(SIGSEGV), "");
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
		flags = avail_heap_flag[i];
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		for (j = 0; j < graph_buf.plane_cnt; j++) {
			ASSERT_NE((uint64_t)graph_buf.virt_addr[j], 0UL);
			if (graph_buf.virt_addr[j] == NULL) {
				return;
			}
			ASSERT_EXIT(read_test(graph_buf.virt_addr[j]), testing::KilledBySignal(SIGSEGV), "");
			ASSERT_EXIT(write_test(graph_buf.virt_addr[j], tmp), testing::KilledBySignal(SIGSEGV), "");
		}
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);

                flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN;
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		for (j = 0; j < graph_buf.plane_cnt; j++) {
			ASSERT_NE((uint64_t)graph_buf.virt_addr[j], 0UL);
			if (graph_buf.virt_addr[j] == NULL) {
				return;
			}
			ASSERT_EXIT(write_test(graph_buf.virt_addr[j], tmp), testing::KilledBySignal(SIGSEGV), "");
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

TEST(MemDeathTest, test_hb_mem_pool_create_read_write_flag) {
	uint64_t i, size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_pool_t pool = {0, };
	uint8_t tmp;

	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < sizeof(avail_heap_flag)/sizeof(avail_heap_flag[0]); i++) {
		printf("%s [%d:%d] Test heap 0x%lx.\n",
			TAG, getpid(), getppid(), avail_heap_flag[i]);
		// test read flag
		flags = avail_heap_flag[i];
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		tmp = 55;
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		ASSERT_EXIT(read_test(com_buf.virt_addr), testing::KilledBySignal(SIGSEGV), "");
		ASSERT_EXIT(write_test(com_buf.virt_addr, tmp), testing::KilledBySignal(SIGSEGV), "");
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);

		flags = avail_heap_flag[i];
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		tmp = 55;
		ASSERT_EXIT(write_test(com_buf.virt_addr, tmp), testing::KilledBySignal(SIGSEGV), "");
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
		flags = avail_heap_flag[i];
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		tmp = 55;
		ASSERT_EXIT(read_test(com_buf.virt_addr), testing::KilledBySignal(SIGSEGV), "");
		ASSERT_EXIT(write_test(com_buf.virt_addr, tmp), testing::KilledBySignal(SIGSEGV), "");
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);

		flags = avail_heap_flag[i];
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		tmp = 55;
		ASSERT_EXIT(write_test(com_buf.virt_addr, tmp), testing::KilledBySignal(SIGSEGV), "");
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_pool_destroy(com_buf.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST(MemDeathTest, test_hb_mem_share_pool_create_read_write_flag) {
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
		flags = avail_heap_flag[i];
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
		tmp = 55;
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		ASSERT_EXIT(read_test(com_buf.virt_addr), testing::KilledBySignal(SIGSEGV), "");
		ASSERT_EXIT(write_test(com_buf.virt_addr, tmp), testing::KilledBySignal(SIGSEGV), "");
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
		ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);

		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN;
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
		tmp = 55;
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		ASSERT_EXIT(write_test(com_buf.virt_addr, tmp), testing::KilledBySignal(SIGSEGV), "");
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
		flags = avail_heap_flag[i];
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
		tmp = 55;
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		ASSERT_EXIT(read_test(com_buf.virt_addr), testing::KilledBySignal(SIGSEGV), "");
		ASSERT_EXIT(write_test(com_buf.virt_addr, tmp), testing::KilledBySignal(SIGSEGV), "");
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
		ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);

		flags = avail_heap_flag[i] | HB_MEM_USAGE_CPU_READ_OFTEN;
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
		tmp = 55;
		ASSERT_NE((uint64_t)com_buf.virt_addr, 0UL);
		if (com_buf.virt_addr == NULL) {
			return;
		}
		ASSERT_EXIT(write_test(com_buf.virt_addr, tmp), testing::KilledBySignal(SIGSEGV), "");
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
		ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//一直分配common buffer内存直到内存不足
TEST(MemDeathTest, test_hb_mem_com_buf_create_memory_over) {
	int32_t ret = 0, i = 0;
	uint64_t size = 1024 * 1024 * 64; // 64M
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_RESERVED;
	hb_mem_common_buf_t com_buf = {0, };
	uint64_t tmp = 0x55;

	ASSERT_EQ(hb_mem_module_open(), 0);

	while (ret == 0) {
		ret = hb_mem_alloc_com_buf(size, flags, &com_buf);
		i++;
		do_sys_command(HB_MEM_USAGE_PRIV_HEAP_RESERVED);
		com_buf.virt_addr[0] = tmp;
		com_buf.virt_addr[size - 1] = tmp;
		printf("times:%d, ret:%d\n", i, ret);
	}

	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}


TEST(MemDeathTest, test_hb_mem_com_buf_create_memory_over2) {
	int32_t ret = 0, i = 0;
	uint64_t size = 1024 * 1024 * 64; // 64M
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
	hb_mem_common_buf_t com_buf = {0, };
	uint64_t tmp = 0x55;

	ASSERT_EQ(hb_mem_module_open(), 0);

	while (ret == 0) {
		ret = hb_mem_alloc_com_buf(size, flags, &com_buf);
		i++;
		do_sys_command(HB_MEM_USAGE_PRIV_HEAP_2_RESERVED);
		com_buf.virt_addr[0] = tmp;
		com_buf.virt_addr[size - 1] = tmp;
		printf("times:%d, ret:%d\n", i, ret);
	}

	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//一直分配graphic buffer内存直到内存不足
TEST(MemDeathTest, test_hb_mem_graph_buf_create_memory_over) {
	int32_t ret = 0, i = 0;
	int32_t w = 3840, h = 2160, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	while (ret == 0) {
		ret = hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf);
		i++;
		printf("times:%d, ret:%d\n", i, ret);
	}

	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), (int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//一直创建内存池，直到内存不足
TEST(MemDeathTest, test_hb_mem_pool_create_memory_over) {
	int32_t ret = 0, i = 0;
	uint64_t size = 1024 * 1024 * 64; // 64M
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_pool_t pool = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	while (ret == 0) {
		ret = hb_mem_pool_create(size, flags, &pool);
		i++;
		printf("times:%d, ret:%d\n", i, ret);
	}

	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//一直创建共享内存池，直到内存不足
TEST(MemDeathTest, test_hb_mem_share_pool_create_memory_over) {
	int32_t ret = 0, i = 0;
	uint64_t num = 10, size = 1024 * 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_share_pool_t pool = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	while (ret == 0) {
		ret = hb_mem_share_pool_create(num, size, flags, &pool);
		i++;
		printf("times:%d, ret:%d\n", i, ret);
	}

	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//一直分配common buffer直到fd不足
TEST(MemDeathTest, test_hb_mem_com_buf_create_fd_over) {
	int32_t ret = 0, i = 0;
	uint64_t size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	while (ret == 0) {
		ret = hb_mem_alloc_com_buf(size, flags, &com_buf);
		i++;
		printf("times:%d, ret:%d\n", i, ret);
	}

	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), (int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//一直分配graphic buffer直到fd不足
TEST(MemDeathTest, test_hb_mem_graph_buf_create_fd_over) {
	int32_t ret = 0, i = 0;
	int32_t w = 640, h = 480, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	while (ret == 0) {
		ret = hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf);
		i++;
		printf("times:%d, ret:%d\n", i, ret);
	}

	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), (int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//一直创建内存池，直到fd不足
TEST(MemDeathTest, test_hb_mem_pool_create_fd_over) {
	int32_t ret = 0, i = 0;
	uint64_t size = 1024 * 128; // 128K
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_pool_t pool = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	while (ret == 0) {
		ret = hb_mem_pool_create(size, flags, &pool);
		i++;
		printf("times:%d, ret:%d\n", i, ret);
	}

	ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), (int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//一直创建共享内存池，直到fd不足
TEST(MemDeathTest, test_hb_mem_share_pool_create_fd_over) {
	int32_t ret = 0, i = 0;
	uint64_t num = 10, size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_share_pool_t pool = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	while (ret == 0) {
		ret = hb_mem_share_pool_create(num, size, flags, &pool);
		i++;
		printf("times:%d, ret:%d\n", i, ret);
	}

	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), (int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//alloc graphic group utill memory lacks
TEST(MemDeathTest, test_hb_mem_graph_buf_group_create_memory_over) {
	int32_t ret = 0, i = 0, index = 0;
	hb_mem_graphic_buf_group_t graph_buf_group = {0, };
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			w[i] = 3840;
			h[i] = 2160;
			format[i] = MEM_PIX_FMT_NV12;
			flags[i] = HB_MEM_USAGE_PRIV_HEAP_DMA | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;;
			stride[i] = 0;
			vstride[i] = 0;
		}
	}

	while (ret == 0) {
		ret = hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap);
		index++;
		printf("times:%d, ret:%d\n", index, ret);
	}

	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), (int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//alloc graphic group utill fd lacks
TEST(MemDeathTest, test_hb_mem_graph_buf_group_create_fd_over) {
	int32_t ret = 0, i = 0, index = 0;
	hb_mem_graphic_buf_group_t graph_buf_group = {0, };
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			w[i] = 640;
			h[i] = 480;
			format[i] = MEM_PIX_FMT_NV12;
			flags[i] = HB_MEM_USAGE_PRIV_HEAP_DMA | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;;
			stride[i] = 0;
			vstride[i] = 0;
		}
	}

	while (ret == 0) {
		ret = hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap);
		index++;
		printf("times:%d, ret:%d\n", index, ret);
	}

	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), (int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//import com buffer utill fd lacks
TEST(MemDeathTest, test_hb_mem_com_buf_import_fd_over) {
	int32_t ret = 0, i = 0;
	uint64_t size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);

	while (ret == 0) {
		ret = hb_mem_import_com_buf(&com_buf, &out_buf);
		i++;
		printf("times:%d, ret:%d\n", i, ret);
	}

	ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf), (int32_t)HB_MEM_ERR_TOO_MANY_FD);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//import graphic buffer utill fd lacks
TEST(MemDeathTest, test_hb_mem_graph_buf_import_fd_over) {
	int32_t ret = 0, i = 0;
	int32_t w = 640, h = 480, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t out_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);

	while (ret == 0) {
		ret = hb_mem_import_graph_buf(&graph_buf, &out_buf);
		i++;
		printf("times:%d, ret:%d\n", i, ret);
	}

	ASSERT_EQ(hb_mem_import_graph_buf(&graph_buf, &out_buf), (int32_t)HB_MEM_ERR_TOO_MANY_FD);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//import share pool buffer utill fd lacks
TEST(MemDeathTest, test_hb_mem_share_pool_buf_import_fd_over) {
	int32_t ret = 0, i = 0;
	uint64_t num = 10, size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_share_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);

	while (ret == 0) {
		ret = hb_mem_import_com_buf(&com_buf, &out_buf);
		i++;
		printf("times:%d, ret:%d\n", i, ret);
	}

	ASSERT_EQ(hb_mem_import_com_buf(&com_buf, &out_buf), (int32_t)HB_MEM_ERR_TOO_MANY_FD);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

//alloc buffer utill share pool memory lack
TEST(MemDeathTest, test_hb_mem_share_pool_buf_alloc_memory_over) {
	int32_t ret = 0, i = 0;
	uint64_t num = 10, size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_share_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);

	while (ret == 0) {
		ret = hb_mem_share_pool_alloc_buf(pool.fd, &com_buf);
		i++;
		printf("times:%d, ret:%d\n", i, ret);
	}

	ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), (int32_t)HB_MEM_ERR_INSUFFICIENT_MEM);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}


}  // namespace test
}  // namespace memAllocator