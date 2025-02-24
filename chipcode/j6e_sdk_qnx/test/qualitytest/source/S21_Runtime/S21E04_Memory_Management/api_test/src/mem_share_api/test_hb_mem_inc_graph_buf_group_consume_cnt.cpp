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
		class TestHbMemIncGraphBufGroupConCnt: public :: testing::Test{
		protected:
			TestHbMemIncGraphBufGroupConCnt(){
				// You can do set-up work for each test here.
			}
			~TestHbMemIncGraphBufGroupConCnt(){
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
			hb_mem_graphic_buf_group_t out_buf_group = {0, };
			int32_t fd = 0, i = 0;
			int32_t loop_time = 50;
			uint32_t bitmap = 0xFF;

			void setup_alloc(int32_t open_flag, int32_t alloc_flag, int32_t import_flag) {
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
						if (import_flag != 0) {
							EXPECT_EQ(hb_mem_import_graph_buf_group(&graph_buf_group, &out_buf_group), 0);
						}
					}
				}
			}

			void teardown_alloc(int32_t close_flag, int32_t free_alloc_flag, int32_t free_import_flag) {
				if (free_import_flag != 0) {
					EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
				}
				if (free_alloc_flag != 0) {
					EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
				}
				if (close_flag != 0) {
					EXPECT_EQ(hb_mem_module_close(), 0);
				}
			}
		};

		//paramter test
		//入参buf_group正常测试，值为alloc的buf_group
		TEST_F(TestHbMemIncGraphBufGroupConCnt, alloc_buf_group) {
			setup_alloc(1, 1, 1);
			EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&graph_buf_group), 0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc(1, 1, 1);
		}

		//入参buf_group正常测试，值为import的buf_group
		TEST_F(TestHbMemIncGraphBufGroupConCnt, import_buf_group) {
			setup_alloc(1, 1, 1);
			EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&out_buf_group), 0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(out_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc(1, 1, 1);
		}

		//入参buf_group异常测试，值为NULL
		TEST_F(TestHbMemIncGraphBufGroupConCnt, buf_group_null) {
			setup_alloc(1, 1, 1);
			EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(NULL), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc(1, 1, 1);
		}

		//flow test
		//流程调用，流程为：不open直接inc
		TEST_F(TestHbMemIncGraphBufGroupConCnt, no_open) {
			setup_alloc(0, 0, 0);
			EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&graph_buf_group), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc(0, 0, 0);
		}

		//流程调用，流程为：不alloc直接inc
		TEST_F(TestHbMemIncGraphBufGroupConCnt, no_alloc) {
			setup_alloc(1, 0, 0);
			EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&graph_buf_group), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc(1, 0, 0);
		}

		//流程调用，流程为：不import直接inc
		TEST_F(TestHbMemIncGraphBufGroupConCnt, no_import) {
			setup_alloc(1, 1, 0);
			EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&out_buf_group), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc(1, 1, 0);
		}

		//流程调用，流程为：alloc之后直接inc
		TEST_F(TestHbMemIncGraphBufGroupConCnt, after_alloc) {
			setup_alloc(1, 1, 0);
			EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&graph_buf_group), 0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc(1, 1, 0);
		}

		//流程调用，流程为：import之后直接inc
		TEST_F(TestHbMemIncGraphBufGroupConCnt, after_import) {
			setup_alloc(1, 1, 1);
			EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&out_buf_group), 0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(out_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc(1, 1, 1);
		}

		//流程调用，流程为：连续inc
		TEST_F(TestHbMemIncGraphBufGroupConCnt, multi_inc) {
			setup_alloc(1, 1, 1);
			EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&out_buf_group), 0);
			EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&out_buf_group), 0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(out_buf_group.graph_group[0].fd[0]), 0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(out_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc(1, 1, 1);
		}

		//流程调用，流程为：dec之后再次inc
		TEST_F(TestHbMemIncGraphBufGroupConCnt, inc_dec_inc) {
			setup_alloc(1, 1, 1);
			EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&out_buf_group), 0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(out_buf_group.graph_group[0].fd[0]), 0);
			EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&out_buf_group), 0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(out_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc(1, 1, 1);
		}

		//流程调用，流程为：free alloc buf后再次inc
		TEST_F(TestHbMemIncGraphBufGroupConCnt, after_free_alloc_buf) {
			setup_alloc(1, 1, 1);
			teardown_alloc(0, 1, 0);
			EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&out_buf_group), 0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(out_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc(1, 0, 1);
		}

		//流程调用，流程为：free import buf后再次inc
		TEST_F(TestHbMemIncGraphBufGroupConCnt, after_free_import_buf) {
			setup_alloc(1, 1, 1);
			teardown_alloc(0, 0, 1);
			EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&graph_buf_group), 0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(graph_buf_group.graph_group[0].fd[0]), 0);
			teardown_alloc(1, 1, 0);
		}

		//流程调用，流程为：完全free后再次inc
		TEST_F(TestHbMemIncGraphBufGroupConCnt, after_free_all_buf) {
			setup_alloc(1, 1, 1);
			teardown_alloc(0, 1, 1);
			EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&graph_buf_group), HB_MEM_ERR_INVALID_FD);
			teardown_alloc(1, 0, 0);
		}

		//流程调用，流程为：close后再次inc
		TEST_F(TestHbMemIncGraphBufGroupConCnt, after_close) {
			setup_alloc(1, 1, 1);
			teardown_alloc(1, 1, 1);
			EXPECT_EQ(hb_mem_inc_graph_buf_group_consume_cnt(&graph_buf_group), HB_MEM_ERR_MODULE_NOT_FOUND);
		}
	}
}