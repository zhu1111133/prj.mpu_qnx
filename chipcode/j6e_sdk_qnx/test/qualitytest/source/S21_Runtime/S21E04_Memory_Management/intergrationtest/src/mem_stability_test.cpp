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

#define TAG "[MemStableTest]"

#define QUEUE_ITEM_CNT 5
#define BACKEND_TYPE_RAW(backend)	(((uint64_t)backend >> 24) & 0xFFu)
#define ENV_HBMEM_CACHEABLE "HBMEM_CACHEABLE"

using namespace ::testing;

namespace memStable {
namespace test {

typedef struct MemShareTestContext {
	int32_t quit;
	int32_t buf_imported;
	int32_t buf_freed;
	int32_t share_client;
	hb_mem_common_buf_t com_buf;
	hb_mem_graphic_buf_t graph_buf;
	hb_mem_graphic_buf_group_t graph_buf_group;
	hb_mem_pool_t pool;
	hb_mem_share_pool_t share_pool;
} MemShareTestContext;

typedef struct MemStableTestContext {
} MemStableTestContext;

class MemStableTest:public testing::Test {
protected:
static void SetUpTestCase() {
    std::cout<<"Setup MemStableTest test case"<<std::endl;
}

static void TearDownTestCase() {
    std::cout<<"Tear down MemStableTest test case"<<std::endl;
}

virtual void SetUp() {
}

virtual void TearDown()
{
}

public:
	int32_t idx;

};

static void hb_mem_alloc_com_buf_thread(void *arg)
{
	uint64_t size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
	ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), (int32_t)0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(com_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(com_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	pthread_exit((void *)0);
}

TEST_F(MemStableTest, test_hb_mem_alloc_com_buf_long_stable_multi_thread) {
	pthread_t *thread_id;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	int32_t i;
	void* retVal;
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;
	uint64_t test_time_in_ms = (uint64_t)mGlobalTestTime * 1000U;
	int32_t thread_num = mGlobalThreadNum;

	ASSERT_GT(thread_num, 0);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	gettimeofday(&start_time, NULL);
	start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000U + start_time.tv_usec / 1000U;
	while (execute_time_in_ms < test_time_in_ms) {
		for (i = 0; i < thread_num; i++) {
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))hb_mem_alloc_com_buf_thread, NULL);
		}

		for (i = 0; i < thread_num; i++) {
			pthread_join(thread_id[i], &retVal);
			//printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
		}

		gettimeofday(&current_time, NULL);
		current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000U + current_time.tv_usec / 1000U;
		execute_time_in_ms = current_time_in_ms - start_time_in_ms;
	}
	free(thread_id);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

static void hb_mem_alloc_graph_buf_thread(void *arg)
{
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), (int32_t)0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(graph_buf.fd[0]), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(graph_buf.fd[0]), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	pthread_exit((void *)0);
}

TEST_F(MemStableTest, test_hb_mem_alloc_graph_buf_long_stable_multi_thread) {
	pthread_t *thread_id;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	int32_t i;
	void* retVal;
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;
	uint64_t test_time_in_ms = (uint64_t)mGlobalTestTime * 1000U;
	int32_t thread_num = mGlobalThreadNum;

	ASSERT_GT(thread_num, 0);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	gettimeofday(&start_time, NULL);
	start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000U + start_time.tv_usec / 1000U;
	while (execute_time_in_ms < test_time_in_ms) {
		for (i = 0; i < thread_num; i++) {
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))hb_mem_alloc_graph_buf_thread, NULL);
		}

		for (i = 0; i < thread_num; i++) {
			pthread_join(thread_id[i], &retVal);
			//printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
		}

		gettimeofday(&current_time, NULL);
		current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000U + current_time.tv_usec / 1000U;
		execute_time_in_ms = current_time_in_ms - start_time_in_ms;
	}
	free(thread_id);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

static void hb_mem_alloc_graph_buf_group_thread(void *arg)
{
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

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
		(int32_t)0);
	ASSERT_EQ(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	pthread_exit((void *)0);
}

TEST_F(MemStableTest, test_hb_mem_alloc_graph_buf_group_long_stable_multi_thread) {
	pthread_t *thread_id;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	int32_t i;
	void* retVal;
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;
	uint64_t test_time_in_ms = (uint64_t)mGlobalTestTime * 1000U;
	int32_t thread_num = mGlobalThreadNum;

	ASSERT_GT(thread_num, 0);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	gettimeofday(&start_time, NULL);
	start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000U + start_time.tv_usec / 1000U;
	while (execute_time_in_ms < test_time_in_ms) {
		for (i = 0; i < thread_num; i++) {
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))hb_mem_alloc_graph_buf_group_thread, NULL);
		}

		for (i = 0; i < thread_num; i++) {
			pthread_join(thread_id[i], &retVal);
			//printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
		}

		gettimeofday(&current_time, NULL);
		current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000U + current_time.tv_usec / 1000U;
		execute_time_in_ms = current_time_in_ms - start_time_in_ms;
	}
	free(thread_id);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

static void hb_mem_alloc_pool_buf_thread(void *arg)
{
	uint64_t alloc_size;
	MemShareTestContext *ctx = (MemShareTestContext *)arg;
	hb_mem_common_buf_t out_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	alloc_size = ctx->pool.page_size;
	ASSERT_EQ(hb_mem_pool_alloc_buf(ctx->pool.fd, alloc_size, &out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), (int32_t)0);

	ASSERT_EQ(hb_mem_module_close(), 0);

	ctx->quit = 1;
	//printf("%s [%d:%ld] thread quits.\n", TAG, getpid(), gettid());
}

TEST_F(MemStableTest, test_hb_mem_alloc_pool_buf_long_stable_multi_thread) {
	uint64_t size = 1024 * 1024 * 4; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	MemShareTestContext *ctx;
	pthread_t *thread_id;
	int32_t i;
	void* retVal;
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;
	uint64_t test_time_in_ms = (uint64_t)mGlobalTestTime * 1000U;
	int32_t thread_num = mGlobalThreadNum;

	ASSERT_GT(thread_num, 0);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	ctx = (MemShareTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, sizeof(*ctx));

	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_pool_create(size, flags, &ctx->pool), 0);
	ASSERT_EQ(hb_mem_get_com_buf(ctx->pool.fd, &ctx->com_buf), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	gettimeofday(&start_time, NULL);
	start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000U + start_time.tv_usec / 1000U;
	while (execute_time_in_ms < test_time_in_ms) {
		for (i = 0; i < thread_num; i++) {
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))hb_mem_alloc_pool_buf_thread, ctx);
		}

		for (i = 0; i < thread_num; i++) {
			pthread_join(thread_id[i], &retVal);
			//printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
		}

		gettimeofday(&current_time, NULL);
		current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000U + current_time.tv_usec / 1000U;
		execute_time_in_ms = current_time_in_ms - start_time_in_ms;
	}
	ASSERT_EQ(hb_mem_pool_destroy(ctx->pool.fd), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	free(thread_id);
	free(ctx);
}

static void do_alloc_share_pool_buf_thread(void *arg)
{
	MemShareTestContext *ctx = (MemShareTestContext *)arg;
	hb_mem_common_buf_t out_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	ASSERT_EQ(hb_mem_share_pool_alloc_buf(ctx->share_pool.fd, &out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), (int32_t)0);

	ASSERT_EQ(hb_mem_module_close(), 0);

	ctx->quit = 1;
	//printf("%s [%d:%ld] thread quits.\n", TAG, getpid(), gettid());
}

TEST_F(MemStableTest, test_hb_mem_alloc_share_pool_buf_long_stable_multi_thread) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	int32_t num = 10;
	uint64_t size = 1024 * 1024 * 4; // 4M
	MemShareTestContext *ctx;
	pthread_t *thread_id;
	int32_t i;
	void* retVal;
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;
	uint64_t test_time_in_ms = (uint64_t)mGlobalTestTime * 1000U;
	int32_t thread_num = mGlobalThreadNum;

	ASSERT_GT(thread_num, 0);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	ctx = (MemShareTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, sizeof(*ctx));

	ASSERT_EQ(hb_mem_module_open(), 0);

	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &ctx->share_pool), 0);
	ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	gettimeofday(&start_time, NULL);
	start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000U + start_time.tv_usec / 1000U;
	while (execute_time_in_ms < test_time_in_ms) {
		for (i = 0; i < thread_num; i++) {
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_alloc_share_pool_buf_thread, ctx);
		}

		for (i = 0; i < thread_num; i++) {
			pthread_join(thread_id[i], &retVal);
			//printf("%s [%d:%ld] thread return = %ld\n", TAG, getpid(), gettid(), (intptr_t)retVal);
		}

		gettimeofday(&current_time, NULL);
		current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000U + current_time.tv_usec / 1000U;
		execute_time_in_ms = current_time_in_ms - start_time_in_ms;
	}

	ASSERT_EQ(hb_mem_share_pool_destroy(ctx->share_pool.fd), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	free(thread_id);
	free(ctx);
}

TEST_F(MemStableTest, test_hb_mem_alloc_com_buf_long_stable_multi_process) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint64_t size = 1024 * 64; // 4k
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t info = {0, };
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;
	uint64_t test_time_in_ms = (uint64_t)mGlobalTestTime * 1000U;

	ASSERT_EQ(hb_mem_module_open(), 0);
	gettimeofday(&start_time, NULL);
	start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000U + start_time.tv_usec / 1000U;
	while (execute_time_in_ms < test_time_in_ms) {
		ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
		ASSERT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), (int32_t)0);
		ASSERT_EQ(hb_mem_inc_user_consume_cnt(com_buf.fd), (int32_t)0);
		ASSERT_EQ(hb_mem_dec_user_consume_cnt(com_buf.fd), (int32_t)0);
		ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		gettimeofday(&current_time, NULL);
		current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000U + current_time.tv_usec / 1000U;
		execute_time_in_ms = current_time_in_ms - start_time_in_ms;
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemStableTest, test_hb_mem_alloc_graph_buf_long_stable_multi_process) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_graphic_buf_t info = {0, };
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;
	uint64_t test_time_in_ms = (uint64_t)mGlobalTestTime * 1000U;

	ASSERT_EQ(hb_mem_module_open(), 0);
	gettimeofday(&start_time, NULL);
	start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000U + start_time.tv_usec / 1000U;
	while (execute_time_in_ms < test_time_in_ms) {
		ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), (int32_t)0);
		//ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_get_graph_buf(graph_buf.fd[0], &info), (int32_t)0);
		ASSERT_EQ(hb_mem_inc_user_consume_cnt(graph_buf.fd[0]), (int32_t)0);
		ASSERT_EQ(hb_mem_dec_user_consume_cnt(graph_buf.fd[0]), (int32_t)0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		gettimeofday(&current_time, NULL);
		current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000U + current_time.tv_usec / 1000U;
		execute_time_in_ms = current_time_in_ms - start_time_in_ms;
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemStableTest, test_hb_mem_alloc_graph_buf_group_long_stable_multi_process) {
	hb_mem_graphic_buf_group_t graph_buf = {0, };
	hb_mem_graphic_buf_group_t info = {0, };
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;
	uint64_t test_time_in_ms = (uint64_t)mGlobalTestTime * 1000U;
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t i;

	ASSERT_EQ(hb_mem_module_open(), 0);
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
	gettimeofday(&start_time, NULL);
	start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000U + start_time.tv_usec / 1000U;
	while (execute_time_in_ms < test_time_in_ms) {
		ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf, bitmap),
			(int32_t)0);
		ASSERT_EQ(hb_mem_get_graph_buf_group(graph_buf.graph_group[0].fd[0], &info), 0);
		ASSERT_EQ(hb_mem_free_buf(graph_buf.graph_group[0].fd[0]), 0);
		gettimeofday(&current_time, NULL);
		current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000U + current_time.tv_usec / 1000U;
		execute_time_in_ms = current_time_in_ms - start_time_in_ms;
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(flags[0] & HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemStableTest, test_hb_mem_alloc_pool_buf_long_stable_multi_process) {
	uint64_t size = 1024 * 1024 * 4; // 4M
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;
	uint64_t test_time_in_ms = (uint64_t)mGlobalTestTime * 1000U;
	hb_mem_pool_t pool = {0, };
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_common_buf_t out_buf = {0, };
	uint64_t alloc_size = 64 * 1024;

	ASSERT_EQ(hb_mem_module_open(), 0);

	gettimeofday(&start_time, NULL);
	start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000U + start_time.tv_usec / 1000U;
	while (execute_time_in_ms < test_time_in_ms) {
		ASSERT_EQ(hb_mem_pool_create(size, flags, &pool), 0);
		ASSERT_EQ(hb_mem_get_com_buf(pool.fd, &com_buf), 0);
		ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, alloc_size, &out_buf), (int32_t)0);
		ASSERT_EQ(hb_mem_pool_free_buf((uint64_t)out_buf.virt_addr), (int32_t)0);
		//ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);
		ASSERT_EQ(hb_mem_pool_destroy(pool.fd), 0);
		gettimeofday(&current_time, NULL);
		current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000U + current_time.tv_usec / 1000U;
		execute_time_in_ms = current_time_in_ms - start_time_in_ms;
	}
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemStableTest, test_hb_mem_alloc_share_pool_buf_long_stable_multi_process) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	int32_t num = 10;
	uint64_t size = 1024 * 1024 * 4; // 4M
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;
	uint64_t test_time_in_ms = (uint64_t)mGlobalTestTime * 1000U;
	hb_mem_share_pool_t share_pool = {0, };
	hb_mem_common_buf_t out_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	gettimeofday(&start_time, NULL);
	start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000U + start_time.tv_usec / 1000U;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &share_pool), 0);
	while (execute_time_in_ms < test_time_in_ms) {
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(share_pool.fd, &out_buf), (int32_t)0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), (int32_t)0);
		gettimeofday(&current_time, NULL);
		current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000U + current_time.tv_usec / 1000U;
		execute_time_in_ms = current_time_in_ms - start_time_in_ms;
	}
	ASSERT_EQ(hb_mem_share_pool_destroy(share_pool.fd), 0);

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

TEST_F(MemStableTest, test_hb_mem_alloc_share_pool_buf_long_stable_multi_process_2) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	int32_t num = 10;
	uint64_t size = 1024 * 1024 * 4; // 4M
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;
	uint64_t test_time_in_ms = (uint64_t)mGlobalTestTime * 1000U;
	hb_mem_share_pool_t share_pool = {0, };
	hb_mem_common_buf_t out_buf = {0, };

	ASSERT_EQ(hb_mem_module_open(), 0);

	gettimeofday(&start_time, NULL);
	start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000U + start_time.tv_usec / 1000U;
	while (execute_time_in_ms < test_time_in_ms) {
		ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &share_pool), 0);
		ASSERT_EQ(hb_mem_share_pool_alloc_buf(share_pool.fd, &out_buf), (int32_t)0);
		ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)out_buf.virt_addr), (int32_t)0);
		ASSERT_EQ(hb_mem_share_pool_destroy(share_pool.fd), 0);
		gettimeofday(&current_time, NULL);
		current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000U + current_time.tv_usec / 1000U;
		execute_time_in_ms = current_time_in_ms - start_time_in_ms;
	}

	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

static void hb_mem_import_com_buf_thread(void *arg)
{
	MemShareTestContext *ctx = (MemShareTestContext *)arg;
	hb_mem_common_buf_t info = {0, };

	ASSERT_EQ(hb_mem_import_com_buf(&ctx->com_buf, &info), (int32_t)0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(ctx->com_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(ctx->com_buf.fd), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(info.fd), 0);
	pthread_exit((void *)0);
}

TEST_F(MemStableTest, test_hb_mem_import_com_buf_long_stable_multi_thread) {
	pthread_t *thread_id;
	uint64_t size = 1024 * 64; // 4k
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	int32_t i;
	void* retVal;
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;
	uint64_t test_time_in_ms = (uint64_t)mGlobalTestTime * 1000U;
	int32_t thread_num = mGlobalThreadNum;
	MemShareTestContext *ctx;

	ASSERT_GT(thread_num, 0);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	ctx = (MemShareTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, sizeof(*ctx));

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &ctx->com_buf), 0);

	gettimeofday(&start_time, NULL);
	start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000U + start_time.tv_usec / 1000U;
	while (execute_time_in_ms < test_time_in_ms) {
		for (i = 0; i < thread_num; i++) {
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))hb_mem_import_com_buf_thread, ctx);
		}

		for (i = 0; i < thread_num; i++) {
			pthread_join(thread_id[i], &retVal);
		}
		//ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
		gettimeofday(&current_time, NULL);
		current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000U + current_time.tv_usec / 1000U;
		execute_time_in_ms = current_time_in_ms - start_time_in_ms;
	}
	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(ctx->com_buf.fd), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	free(thread_id);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

static void hb_mem_import_graph_buf_thread(void *arg)
{
	MemShareTestContext *ctx = (MemShareTestContext *)arg;
	hb_mem_graphic_buf_t info = {0, };

	ASSERT_EQ(hb_mem_import_graph_buf(&ctx->graph_buf, &info), (int32_t)0);
	ASSERT_EQ(hb_mem_inc_user_consume_cnt(ctx->graph_buf.fd[0]), (int32_t)0);
	ASSERT_EQ(hb_mem_dec_user_consume_cnt(ctx->graph_buf.fd[0]), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(info.fd[0]), 0);
	pthread_exit((void *)0);
}

TEST_F(MemStableTest, test_hb_mem_import_graph_buf_long_stable_multi_thread) {
	pthread_t *thread_id;
	int32_t w = 1920, h = 1080, format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	int32_t i;
	void* retVal;
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;
	uint64_t test_time_in_ms = (uint64_t)mGlobalTestTime * 1000U;
	int32_t thread_num = mGlobalThreadNum;
	MemShareTestContext *ctx;

	ASSERT_GT(thread_num, 0);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	ctx = (MemShareTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, sizeof(*ctx));

	ASSERT_EQ(hb_mem_module_open(), 0);
	ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &ctx->graph_buf), (int32_t)0);

	gettimeofday(&start_time, NULL);
	start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000U + start_time.tv_usec / 1000U;
	while (execute_time_in_ms < test_time_in_ms) {
		for (i = 0; i < thread_num; i++) {
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))hb_mem_import_graph_buf_thread, ctx);
		}

		for (i = 0; i < thread_num; i++) {
			pthread_join(thread_id[i], &retVal);
		}
		//ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
		gettimeofday(&current_time, NULL);
		current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000U + current_time.tv_usec / 1000U;
		execute_time_in_ms = current_time_in_ms - start_time_in_ms;
	}

	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(ctx->graph_buf.fd[0]), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	free(thread_id);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

static void hb_mem_import_graph_buf_group_thread(void *arg)
{
	MemShareTestContext *ctx = (MemShareTestContext *)arg;
	hb_mem_graphic_buf_group_t info = {0, };

	ASSERT_EQ(hb_mem_import_graph_buf_group(&ctx->graph_buf_group, &info), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(info.graph_group[0].fd[0]), 0);
	pthread_exit((void *)0);
}

TEST_F(MemStableTest, test_hb_mem_import_graph_buf_group_long_stable_multi_thread) {
	pthread_t *thread_id;
	uint32_t bitmap = 0xFF;
	int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	int32_t i;
	void* retVal;
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;
	uint64_t test_time_in_ms = (uint64_t)mGlobalTestTime * 1000U;
	int32_t thread_num = mGlobalThreadNum;
	MemShareTestContext *ctx;

	ASSERT_GT(thread_num, 0);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	ctx = (MemShareTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, sizeof(*ctx));

	ASSERT_EQ(hb_mem_module_open(), 0);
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
	ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &ctx->graph_buf_group, bitmap),
		(int32_t)0);

	gettimeofday(&start_time, NULL);
	start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000U + start_time.tv_usec / 1000U;
	while (execute_time_in_ms < test_time_in_ms) {
		for (i = 0; i < thread_num; i++) {
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))hb_mem_import_graph_buf_group_thread, ctx);
		}

		for (i = 0; i < thread_num; i++) {
			pthread_join(thread_id[i], &retVal);
		}
		gettimeofday(&current_time, NULL);
		current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000U + current_time.tv_usec / 1000U;
		execute_time_in_ms = current_time_in_ms - start_time_in_ms;
	}

	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_free_buf(ctx->graph_buf_group.graph_group[0].fd[0]), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	free(thread_id);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

static void do_import_share_pool_buf_thread(void *arg)
{
	MemShareTestContext *ctx = (MemShareTestContext *)arg;
	hb_mem_common_buf_t out_buf = {0, };

	ASSERT_EQ(hb_mem_import_com_buf(&ctx->com_buf, &out_buf), (int32_t)0);
	ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
	pthread_exit((void *)0);
}

TEST_F(MemStableTest, test_hb_mem_import_share_pool_buf_long_stable_multi_thread) {
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	int32_t num = 10;
	uint64_t size = 1024 * 1024 * 4; // 4M
	MemShareTestContext *ctx;
	pthread_t *thread_id;
	int32_t i;
	void* retVal;
	struct timeval start_time;
	struct timeval current_time;
	uint64_t start_time_in_ms;
	uint64_t current_time_in_ms;
	uint64_t execute_time_in_ms = 0;
	uint64_t test_time_in_ms = (uint64_t)mGlobalTestTime * 1000U;
	int32_t thread_num = mGlobalThreadNum;

	ASSERT_GT(thread_num, 0);
	thread_id = (pthread_t *)malloc(thread_num * sizeof(pthread_t));
	ASSERT_NE(thread_id, nullptr);
	memset(thread_id, 0, thread_num * sizeof(pthread_t));

	ctx = (MemShareTestContext *)malloc(sizeof(*ctx));
	ASSERT_NE(ctx, nullptr);
	memset(ctx, 0x00, sizeof(*ctx));

	ASSERT_EQ(hb_mem_module_open(), 0);

	flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN ;
	ASSERT_EQ(hb_mem_share_pool_create(num, size, flags, &ctx->share_pool), 0);
	//ASSERT_EQ(do_sys_command(flags & HB_MEM_USAGE_PRIV_MASK), 0);

	ASSERT_EQ(hb_mem_share_pool_alloc_buf(ctx->share_pool.fd, &ctx->com_buf), (int32_t)0);

	gettimeofday(&start_time, NULL);
	start_time_in_ms = ((uint64_t)start_time.tv_sec) * 1000U + start_time.tv_usec / 1000U;
	while (execute_time_in_ms < test_time_in_ms) {
		for (i = 0; i < thread_num; i++) {
			pthread_create(&thread_id[i], NULL, (void* (*)(void*))do_import_share_pool_buf_thread, ctx);
		}

		for (i = 0; i < thread_num; i++) {
			pthread_join(thread_id[i], &retVal);
		}
		//ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
		gettimeofday(&current_time, NULL);
		current_time_in_ms = ((uint64_t)current_time.tv_sec) * 1000U + current_time.tv_usec / 1000U;
		execute_time_in_ms = current_time_in_ms - start_time_in_ms;
	}

	ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t)ctx->com_buf.virt_addr), (int32_t)0);
	ASSERT_EQ(hb_mem_share_pool_destroy(ctx->share_pool.fd), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
	ASSERT_EQ(hb_mem_module_close(), 0);
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

	free(thread_id);
	free(ctx);
}

TEST_F(MemStableTest, test_hb_mem_import_com_buf_long_stable_multi_process) {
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
			ASSERT_EQ(hb_mem_import_com_buf(&com_buf_data.buf, &out_buf), (int32_t)0);
			//ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
			ASSERT_EQ(hb_mem_inc_user_consume_cnt(out_buf.fd), (int32_t)0);
			ASSERT_EQ(hb_mem_dec_user_consume_cnt(out_buf.fd), (int32_t)0);

			ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
			//ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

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

TEST_F(MemStableTest, test_hb_mem_import_graph_buf_long_stable_multi_process) {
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
			ASSERT_EQ(hb_mem_import_graph_buf(&graph_buf_data.buf, &out_buf), (int32_t)0);
			//ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
			ASSERT_EQ(hb_mem_inc_user_consume_cnt(out_buf.fd[0]), (int32_t)0);
			ASSERT_EQ(hb_mem_dec_user_consume_cnt(out_buf.fd[0]), (int32_t)0);

			ASSERT_EQ(hb_mem_free_buf(out_buf.fd[0]), 0);
			//ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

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

TEST_F(MemStableTest, test_hb_mem_import_graph_buf_group_long_stable_multi_process) {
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
			ASSERT_EQ(hb_mem_import_graph_buf_group(&graph_buf_data.buf, &out_buf), (int32_t)0);
			//ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

			ASSERT_EQ(hb_mem_free_buf(out_buf.graph_group[0].fd[0]), 0);
			//ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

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

TEST_F(MemStableTest, test_hb_mem_import_share_pool_buf_long_stable_multi_process) {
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
			ASSERT_EQ(hb_mem_import_com_buf(&com_buf_data.buf, &out_buf), (int32_t)0);
			//ASSERT_EQ(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

			ASSERT_EQ(hb_mem_free_buf(out_buf.fd), 0);
			//ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);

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

static void *multi_thread_share_pool_alloc(void *arg){
	int32_t m_buf_num = *(int32_t *)arg;
	hb_mem_common_buf_t m_com_buf = {0, };
	hb_mem_share_pool_t m_share_pool = {0, };
	uint64_t size = 1024 * 1024 * 4;
	int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	uint8_t tmp = 0x55;

	EXPECT_EQ(hb_mem_module_open(), 0);
	EXPECT_EQ(hb_mem_share_pool_create(m_buf_num, size, flags, &m_share_pool), 0);
	EXPECT_EQ(hb_mem_share_pool_alloc_buf(m_share_pool.fd, &m_com_buf), 0);
	if (m_com_buf.virt_addr == NULL) {
		EXPECT_EQ((uint64_t)m_com_buf.virt_addr, 0UL);
		EXPECT_EQ(hb_mem_module_close(), 0);
		return NULL;
	}
	memset(m_com_buf.virt_addr, tmp, m_com_buf.size);
	EXPECT_EQ(m_com_buf.virt_addr[0], tmp);
	EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_com_buf.virt_addr), 0);
	EXPECT_EQ(hb_mem_share_pool_destroy(m_share_pool.fd), 0);
	EXPECT_EQ(hb_mem_module_close(), 0);

	return NULL;
}

//Multi threaded alloc
TEST_F(MemStableTest, test_share_pool_multi_thread_alloc){
	pthread_t m_multi_thread_alloc[10];
	int32_t m_buf_num = 10;

	for (int32_t m_i = 0; m_i < 10; m_i++){
		pthread_create(&m_multi_thread_alloc[m_i], NULL, multi_thread_share_pool_alloc, (void *)&m_buf_num);
	}
	for (int32_t m_i = 0; m_i < 10; m_i++){
		pthread_join(m_multi_thread_alloc[m_i],NULL);
	}
	ASSERT_NE(do_sys_command(HB_MEM_USAGE_PRIV_MASK), 0);
}

}  // namespace test
}  // namespace memAllocator