/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <gtest/gtest.h>
#include <hb_mem_mgr.h>
#include <hb_mem_err.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/syscall.h>

#include "../include/common.h"

namespace hbmem_alloc_test{
	namespace test{
		// The fixture for testing class hb_lkof_init.
		class TestHbMemGetGraphBufGroupVaddr: public :: testing::Test{
		protected:
			TestHbMemGetGraphBufGroupVaddr(){
				// You can do set-up work for each test here.
			}
			~TestHbMemGetGraphBufGroupVaddr(){
				// You can do clean-up work that doesn't throw exceptions here.
			}

			int32_t s_w = 1280, s_h = 720;
			int32_t s_format = MEM_PIX_FMT_YUV400;
			int64_t s_flags = HB_MEM_USAGE_CPU_READ_OFTEN;
			int32_t s_stride = 0;
			int32_t s_vstride = 0;
			int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
			int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
			int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
			int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
			int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
			int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
			hb_mem_graphic_buf_group_t graph_buf_group = {0, };
			hb_mem_graphic_buf_group_t info = {0, };
			hb_mem_graphic_buf_group_t info2 = {0, };
			hb_mem_common_buf_t com_buf = {0, };
			int32_t fd = 0, i = 0;
			uint32_t offset = 1;
			int32_t loop_time = 50;
			uint32_t bitmap = 0xFF;

			void setup_alloc(int32_t open_flag, int32_t alloc_flag) {
				if (open_flag != 0) {
					EXPECT_EQ(hb_mem_module_open(), 0);
					if (alloc_flag != 0) {
						for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
							if (bitmap & (1u << i)) {
								w[i] = s_w;
								h[i] = s_h;
								format[i] = s_format;
								flags[i] = s_flags;
								stride[i] = s_stride;
								vstride[i] = s_vstride;
							}
						}
						EXPECT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
					}
				}
			}

			void teardown_alloc(int32_t close_flag, int32_t free_flag) {
				if (free_flag != 0) {
					EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
				}
				if (close_flag != 0) {
					EXPECT_EQ(hb_mem_module_close(), 0);
				}
			}
		};

		//parameters test
		//入参virt_addr正常测试，值为遍历buf_group组内得所有buf.vaddr
		TEST_F(TestHbMemGetGraphBufGroupVaddr, normal) {
			setup_alloc(1, 1);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr((uint64_t)graph_buf_group.graph_group[i].virt_addr[0], &info), 0);
				}
			}
			teardown_alloc(1, 1);
		}

		//入参virt_addr正常测试，值为遍历buf_group组内得所有buf.vaddr + offest
		TEST_F(TestHbMemGetGraphBufGroupVaddr, vaddr_offset) {
			setup_alloc(1, 1);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr((uint64_t)graph_buf_group.graph_group[i].virt_addr[0] + 1, &info), 0);
				}
			}
			teardown_alloc(1, 1);
		}

		//入参virt_addr异常测试，值为NULL
		TEST_F(TestHbMemGetGraphBufGroupVaddr, vaddr_0) {
			setup_alloc(1, 1);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr(0, &info), HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			teardown_alloc(1, 1);
		}

		//入参virt_addr异常测试，值为非法的vaddr
		TEST_F(TestHbMemGetGraphBufGroupVaddr, vaddr__1) {
			setup_alloc(1, 1);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr(-1, &info), HB_MEM_ERR_INVALID_VADDR);
				}
			}
			teardown_alloc(1, 1);
		}

		//入参virt_addr异常测试，值为其他alloc分配出的vaddr
		TEST_F(TestHbMemGetGraphBufGroupVaddr, vaddr_other) {
			uint64_t size = 4 * 1024 * 1024;

			setup_alloc(1, 1);
			ASSERT_EQ(hb_mem_alloc_com_buf(size, s_flags, &com_buf), 0);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr((uint64_t)com_buf.virt_addr, &info), HB_MEM_ERR_INVALID_VADDR);
				}
			}
			ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			teardown_alloc(1, 1);
		}

		//入参buf_group异常测试，值为NULL
		TEST_F(TestHbMemGetGraphBufGroupVaddr, buf_group_null) {
			setup_alloc(1, 1);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr((uint64_t)graph_buf_group.graph_group[i].virt_addr[0], NULL), HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			teardown_alloc(1, 1);
		}

		//flow test
		//流程调用，流程为不open直接get
		TEST_F(TestHbMemGetGraphBufGroupVaddr, no_open) {
			setup_alloc(0, 0);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr(1, &info), HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
			teardown_alloc(0, 0);
		}

		//流程调用，流程为: 不alloc直接get
		TEST_F(TestHbMemGetGraphBufGroupVaddr, no_alloc) {
			setup_alloc(1, 0);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr((uint64_t)graph_buf_group.graph_group[i].virt_addr[0], &info), HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			teardown_alloc(1, 0);
		}

		//流程调用，流程为: 连续get
		TEST_F(TestHbMemGetGraphBufGroupVaddr, multi_get) {
			setup_alloc(1, 1);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr((uint64_t)graph_buf_group.graph_group[i].virt_addr[0], &info), 0);
					ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr((uint64_t)graph_buf_group.graph_group[i].virt_addr[0], &info2), 0);
				}
			}
			teardown_alloc(1, 1);
		}

		//流程调用，流程为: free后get
		TEST_F(TestHbMemGetGraphBufGroupVaddr, after_free) {
			setup_alloc(1, 1);
			teardown_alloc(0, 1);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr((uint64_t)graph_buf_group.graph_group[i].virt_addr[0], &info), HB_MEM_ERR_INVALID_VADDR);
				}
			}
			teardown_alloc(1, 0);
		}

		//流程调用，流程为: close后get
		TEST_F(TestHbMemGetGraphBufGroupVaddr, after_close) {
			setup_alloc(1, 1);
			teardown_alloc(1, 1);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					ASSERT_EQ(hb_mem_get_graph_buf_group_with_vaddr((uint64_t)graph_buf_group.graph_group[i].virt_addr[0], &info), HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}
	}
}