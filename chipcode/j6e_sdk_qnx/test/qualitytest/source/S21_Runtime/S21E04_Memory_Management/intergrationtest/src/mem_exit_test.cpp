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

#define TAG "[MemExitTest]"

#define QUEUE_ITEM_CNT 5
#define BACKEND_TYPE_RAW(backend)	(((uint64_t)backend >> 24) & 0xFFu)
#define ENV_HBMEM_CACHEABLE "HBMEM_CACHEABLE"

using namespace ::testing;

namespace memExit {
namespace test {

typedef struct MemExitTestContext {
} MemExitTestContext;

class MemExitTest:public testing::Test {
protected:
static void SetUpTestCase() {
	std::cout<<"Setup MemExitTest test case"<<std::endl;
}

static void TearDownTestCase() {
	std::cout<<"Tear down MemExitTest test case"<<std::endl;
}

virtual void SetUp() {
}

virtual void TearDown()
{
}

public:
	int32_t idx;

};

TEST_F(MemExitTest, test_hb_mem_alloc_com_buf_exit1) {
	uint32_t major, minor, patch;
	uint64_t size = 1024 * 64; // 64k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };
	uint64_t offset = 0, offset_size;
	int32_t valid;
	uint64_t phys_addr;

	while(1) {
		ASSERT_EQ(hb_mem_module_open(), 0);

		ASSERT_EQ(hb_mem_get_version(&major, &minor, &patch), 0);
		ASSERT_EQ(major, (uint32_t)USER_API_VERSION_MAJOR);
		ASSERT_EQ(minor, (uint32_t)USER_API_VERSION_MINOR);
		ASSERT_EQ(patch, (uint32_t)USER_API_VERSION_PATCH);

		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
		ASSERT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, com_buf.size, &valid), (int32_t)0);
		ASSERT_EQ(hb_mem_get_phys_addr((uint64_t)com_buf.virt_addr, &phys_addr), (int32_t)0);
		ASSERT_EQ(phys_addr, com_buf.phys_addr);
		offset_size = size;
		ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), (int32_t)0);
		offset_size = size;
		ASSERT_EQ(hb_mem_flush_buf(com_buf.fd, offset, offset_size), (int32_t)0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		ASSERT_EQ(hb_mem_module_close(), 0);
	}
}

TEST_F(MemExitTest, test_hb_mem_alloc_graph_buf_exit1) {
	int32_t w = 1280, h = 720, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	hb_mem_graphic_buf_t out_buf = {0, };

	// open module
	ASSERT_EQ(hb_mem_module_open(), 0);

	while(1) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), 0);
		ASSERT_EQ(hb_mem_import_graph_buf(&graph_buf, &out_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(out_buf.fd[0]), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemExitTest, test_hb_mem_alloc_graph_buf_group_exit1) {
	hb_mem_graphic_buf_group_t graph_buf = {0, };
	hb_mem_graphic_buf_group_t info = {0, };
	hb_mem_graphic_buf_group_t out_buf = {0, };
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
	while(1) {
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
		ASSERT_EQ(hb_mem_import_graph_buf_group(&graph_buf, &out_buf), 0);
		ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(out_buf.graph_group[0].fd[0]), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
}

TEST_F(MemExitTest, test_hb_mem_alloc_pool_exit1) {
	uint64_t size = 1024 * 1024 * 4, alloc_size; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	hb_mem_pool_t pool = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	while(1) {
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		alloc_size = pool.page_size;
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
		ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), 0);
		ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemExitTest, test_hb_mem_alloc_share_pool_exit1) {
	uint64_t num = 10;
	uint64_t size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_share_pool_t pool = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	// test ip flags to confirm the ip names
	while(1) {
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
		ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr), 0);
		ASSERT_EQ(hb_mem_share_pool_destroy(com_buf.fd), 0);
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemExitTest, test_hb_mem_import_com_buf_exit_multi_process) {
	uint64_t size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;

	if (mGlobalMainProcess > 0) {
		//child process
		hb_mem_common_buf_t out_buf = {0, };
		mult_proc_data_t_common com_buf_data = {0, };
		uint64_t test_time_in_ms = (uint64_t)mGlobalTestTime * 1000U;

		//printf("in child process[%d]\n", getpid());
		op_fifo_common(0, mGlobalMainProcess, 1, &com_buf_data);
		ASSERT_EQ(hb_mem_module_open(), 0);

		gettimeofday(&start_time, NULL);
		start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000U + start_time.tv_usec / 1000U;
		while (execute_time_in_ms < test_time_in_ms) {
			(void)hb_mem_import_com_buf(&com_buf_data.buf, &out_buf);
			(void)hb_mem_free_buf(out_buf.fd);

			gettimeofday(&current_time, NULL);
			current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000U + current_time.tv_usec / 1000U;
			execute_time_in_ms = current_time_in_ms - start_time_in_ms;
		}

		ASSERT_EQ(hb_mem_module_close(), 0);
	} else {
		//parent process
		mult_proc_data_t_common com_buf_data = {0, };
		uint64_t sleep_time_s = (uint64_t)mGlobalTestTime + (uint64_t)mGlobalThreadNum * 2;

		//printf("in parent process\n");
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf_data.buf), 0);

		for (int32_t i = 1; i < mGlobalThreadNum; i++) {
			creat_fifo(0, i + 1);
			op_fifo_common(0, i + 1, 0, &com_buf_data);
		}

		//主进程多睡眠5s，等待子进程都操作完毕
		//printf("ready to sleep\n");
		sleep(sleep_time_s);

		ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(com_buf_data.buf.fd), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_module_close(), 0);
	}
}

TEST_F(MemExitTest, test_hb_mem_import_graph_buf_exit_multi_process) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;

	if (mGlobalMainProcess > 0) {
		//child process
		hb_mem_graphic_buf_t out_buf = {0, };
		mult_proc_data_t_graphic graph_buf_data = {0, };
		uint64_t test_time_in_ms = (uint64_t)mGlobalTestTime * 1000U;

		//printf("in child process[%d]\n", getpid());
		op_fifo_graphic(0, mGlobalMainProcess, 1, &graph_buf_data);
		ASSERT_EQ(hb_mem_module_open(), 0);

		gettimeofday(&start_time, NULL);
		start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000U + start_time.tv_usec / 1000U;
		while (execute_time_in_ms < test_time_in_ms) {
			(void)hb_mem_import_graph_buf(&graph_buf_data.buf, &out_buf);
			(void)hb_mem_free_buf(out_buf.fd[0]);

			gettimeofday(&current_time, NULL);
			current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000U + current_time.tv_usec / 1000U;
			execute_time_in_ms = current_time_in_ms - start_time_in_ms;
		}

		ASSERT_EQ(hb_mem_module_close(), 0);
	} else {
		//parent process
		mult_proc_data_t_graphic graph_buf_data = {0, };
		uint64_t sleep_time_s = (uint64_t)mGlobalTestTime + mGlobalThreadNum * 2;

		//printf("in parent process\n");
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf_data.buf), (int32_t)0);

		//为每个子进程创建fifo
		//mGlobalThreadNum中有一个是主进程，所以少一次循环
		for (int32_t i = 1; i < mGlobalThreadNum; i++) {
			creat_fifo(0, i + 1);
			op_fifo_graphic(0, i + 1, 0, &graph_buf_data);
		}

		//主进程多睡眠5s，等待子进程都操作完毕
		//printf("ready to sleep\n");
		sleep(sleep_time_s);

		ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf_data.buf.fd[0]), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_module_close(), 0);
	}
}

TEST_F(MemExitTest, test_hb_mem_import_graph_buf_group_exit_multi_process) {
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t i;

	for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if (bitmap & (1u << i)) {
			w[i] = 1280;
			h[i] = 720;
			format[i] = MEM_PIX_FMT_NV12;
			flags[i] = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;;
			stride[i] = 0;
			vstride[i] = 0;
		}
	}

	if (mGlobalMainProcess > 0) {
		//child process
		hb_mem_graphic_buf_group_t out_buf = {0, };
		mult_proc_data_t_graphic_group graph_buf_data = {0, };
		uint64_t test_time_in_ms = (uint64_t)mGlobalTestTime * 1000U;

		//printf("in child process[%d]\n", getpid());
		op_fifo_graphic_group(0, mGlobalMainProcess, 1, &graph_buf_data);
		ASSERT_EQ(hb_mem_module_open(), 0);

		gettimeofday(&start_time, NULL);
		start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000U + start_time.tv_usec / 1000U;
		while (execute_time_in_ms < test_time_in_ms) {
			(void)hb_mem_import_graph_buf_group(&graph_buf_data.buf, &out_buf);
			(void)hb_mem_free_buf(out_buf.graph_group[0].fd[0]);

			gettimeofday(&current_time, NULL);
			current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000U + current_time.tv_usec / 1000U;
			execute_time_in_ms = current_time_in_ms - start_time_in_ms;
		}

		ASSERT_EQ(hb_mem_module_close(), 0);
	} else {
		//parent process
		mult_proc_data_t_graphic_group graph_buf_data = {0, };
		uint64_t sleep_time_s = (uint64_t)mGlobalTestTime + mGlobalThreadNum * 2;

		//printf("in parent process\n");
		ASSERT_EQ(hb_mem_module_open(), 0);
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_data.buf, bitmap), (int32_t)0);

		//为每个子进程创建fifo
		//mGlobalThreadNum中有一个是主进程，所以少一次循环
		for (int32_t i = 1; i < mGlobalThreadNum; i++) {
			creat_fifo(0, i + 1);
			op_fifo_graphic_group(0, i + 1, 0, &graph_buf_data);
		}

		//主进程多睡眠5s，等待子进程都操作完毕
		//printf("ready to sleep\n");
		sleep(sleep_time_s);

		ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf_data.buf.graph_group[0].fd[0]), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_module_close(), 0);
	}
}

TEST_F(MemExitTest, test_hb_mem_import_share_pool_buf_exit_multi_process) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	int32_t num = 10;
	uint64_t size = 1024 * 1024 * 4; // 4M
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;

	if (mGlobalMainProcess > 0) {
		//child process
		hb_mem_common_buf_t out_buf = {0, };
		mult_proc_data_t_common com_buf_data = {0, };
		uint64_t test_time_in_ms = (uint64_t)mGlobalTestTime * 1000U;

		//printf("in child process[%d]\n", getpid());
		op_fifo_common(0, mGlobalMainProcess, 1, &com_buf_data);
		ASSERT_EQ(hb_mem_module_open(), 0);

		gettimeofday(&start_time, NULL);
		start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000U + start_time.tv_usec / 1000U;
		while (execute_time_in_ms < test_time_in_ms) {
			(void)hb_mem_import_com_buf(&com_buf_data.buf, &out_buf);
			(void)hb_mem_free_buf(out_buf.fd);

			gettimeofday(&current_time, NULL);
			current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000U + current_time.tv_usec / 1000U;
			execute_time_in_ms = current_time_in_ms - start_time_in_ms;
		}

		ASSERT_EQ(hb_mem_module_close(), 0);
	} else {
		//parent process
		mult_proc_data_t_common com_buf_data = {0, };
		hb_mem_share_pool_t share_pool = {0, };
		uint64_t sleep_time_s = (uint64_t)mGlobalTestTime + (uint64_t)mGlobalThreadNum * 2;

		//printf("in parent process\n");
		ASSERT_EQ(hb_mem_module_open(), 0);

		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &share_pool), 0);
		//ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

		ASSERT_EQ(hb_mem_share_pool_alloc_buf(share_pool.fd, &com_buf_data.buf), (int32_t)0);

		//为每个子进程创建fifo
		//mGlobalThreadNum中有一个是主进程，所以少一次循环
		for (int32_t i = 1; i < mGlobalThreadNum; i++) {
			creat_fifo(0, i + 1);
			op_fifo_common(0, i + 1, 0, &com_buf_data);
		}

		//主进程多睡眠5s，等待子进程都操作完毕
		//printf("ready to sleep\n");
		sleep(sleep_time_s);

		ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf_data.buf.virt_addr), (int32_t)0);
		ASSERT_EQ(hb_mem_share_pool_destroy(share_pool.fd), 0);
		ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_module_close(), 0);
	}
}


}  // namespace test
}  // namespace memAllocator