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
		class TestHbMemGetBufAndType: public :: testing::Test{
		protected:
			static void SetUpTestCase() {
				std::cout<<"Setup MemApiTest test case"<<std::endl;
			}

			static void TearDownTestCase() {
				std::cout<<"Tear down MemApiTest test case"<<std::endl;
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
			hb_mem_graphic_buf_group_t buf_group_info = {0, };
			hb_mem_graphic_buf_t graph_buf = {0, };
			hb_mem_graphic_buf_t graph_buf_info = {0, };
			hb_mem_common_buf_t com_buf = {0, };
			hb_mem_common_buf_t com_buf_info = {0, };
			hb_mem_share_pool_t pool = {0, };
			int32_t fd = 0, i = 0, num = 10;
			int32_t loop_time = 50;
			uint32_t bitmap = 0xFF;
			uint64_t size = 4 * 1024 * 1024;
			hb_mem_buffer_type_t type;

			void setup_alloc(int32_t open_flag, int32_t alloc_com_flag, int32_t alloc_graph_flag, int32_t alloc_graph_group_flag, int32_t alloc_share_pool_buf_flag) {
				if (open_flag != 0) {
					EXPECT_EQ(hb_mem_module_open(), 0);
					if (alloc_com_flag != 0) {
						EXPECT_EQ(hb_mem_alloc_com_buf(size, s_flags, &com_buf), 0);
						return;
					}
					if (alloc_graph_flag != 0) {
						EXPECT_EQ(hb_mem_alloc_graph_buf(s_w, s_h, s_format, s_flags, s_stride, s_vstride, &graph_buf), 0);
						return;
					}
					if (alloc_share_pool_buf_flag != 0) {
						EXPECT_EQ(hb_mem_share_pool_create(num, size, s_flags, &pool), 0);
						EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &com_buf), 0);
						return;
					}
					if (alloc_graph_group_flag != 0) {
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

			void teardown_alloc(int32_t close_flag, int32_t free_com_flag, int32_t free_graph_flag, int32_t free_graph_group_flag, int32_t free_share_pool_buf_flag) {
				if (free_com_flag != 0) {
					EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
				}
				if (free_graph_flag != 0) {
					EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
				}
				if (free_share_pool_buf_flag != 0) {
					EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )com_buf.virt_addr), 0);
					EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd), 0);
				}
				if (free_graph_group_flag != 0) {
					EXPECT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
				}
				if (close_flag != 0) {
					EXPECT_EQ(hb_mem_module_close(), 0);
				}
			}
		};

		//parameters test
		//com_buf，入参vaddr正常测试，值为com_buf.vaddr
		TEST_F(TestHbMemGetBufAndType, com_buf_vaddr) {
			setup_alloc(1, 1, 0, 0, 0);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_buf_info, &graph_buf_info, &buf_group_info), 0);
			teardown_alloc(1, 1, 0, 0, 0);
		}

		//com_buf，入参vaddr正常测试，值为com_buf.vaddr + offest
		TEST_F(TestHbMemGetBufAndType, com_buf_vaddr_offset) {
			setup_alloc(1, 1, 0, 0, 0);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr + 1, &type, &com_buf_info, &graph_buf_info, &buf_group_info), 0);
			teardown_alloc(1, 1, 0, 0, 0);
		}

		//com_buf，入参vaddr异常测试，值为非法地址
		TEST_F(TestHbMemGetBufAndType, com_buf_vaddr__1) {
			setup_alloc(1, 1, 0, 0, 0);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr(-1, &type, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_INVALID_VADDR);
			teardown_alloc(1, 1, 0, 0, 0);
		}

		//com_buf，入参vaddr异常测试，值为NULL
		TEST_F(TestHbMemGetBufAndType, com_buf_vaddr_null) {
			setup_alloc(1, 1, 0, 0, 0);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr(0, &type, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc(1, 1, 0, 0, 0);
		}

		//com_buf，入参type异常测试，值为NULL
		TEST_F(TestHbMemGetBufAndType, com_buf_type_null) {
			setup_alloc(1, 1, 0, 0, 0);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, NULL, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc(1, 1, 0, 0, 0);
		}

		//com_buf，入参com_buf异常测试，值为NULL
		TEST_F(TestHbMemGetBufAndType, com_buf_com_buf_null) {
			setup_alloc(1, 1, 0, 0, 0);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, NULL, &graph_buf_info, &buf_group_info), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc(1, 1, 0, 0, 0);
		}

		//com_buf，入参graph_buf异常测试，值为NULL
		TEST_F(TestHbMemGetBufAndType, com_buf_graph_buf_null) {
			setup_alloc(1, 1, 0, 0, 0);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_buf_info, NULL, &buf_group_info), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc(1, 1, 0, 0, 0);
		}

		//com_buf，入参graph_group异常测试，值为NULL
		TEST_F(TestHbMemGetBufAndType, com_buf_graph_group_null) {
			setup_alloc(1, 1, 0, 0, 0);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_buf_info, &graph_buf_info, NULL), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc(1, 1, 0, 0, 0);
		}

		//graph_buf，入参vaddr正常测试，值为graph_buf.vaddr，flag带HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF，plane_cnt个vaddr都测下
		TEST_F(TestHbMemGetBufAndType, graph_buf_vaddr_contig) {
			s_flags |= HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
			setup_alloc(1, 0, 1, 0, 0);
			for (int32_t i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_buf_info, &graph_buf_info, &buf_group_info), 0);
			}
			teardown_alloc(1, 0, 1, 0, 0);
		}

		//graph_buf，入参vaddr正常测试，值为graph_buf.vaddr + offest，flag带HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF，
		TEST_F(TestHbMemGetBufAndType, graph_buf_vaddr_offset_contig) {
			s_flags |= HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
			setup_alloc(1, 0, 1, 0, 0);
			for (int32_t i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] + 1, &type, &com_buf_info, &graph_buf_info, &buf_group_info), 0);
			}
			teardown_alloc(1, 0, 1, 0, 0);
		}

		//graph_buf，入参vaddr正常测试，值为graph_buf.vaddr，flag不带HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF，plane_cnt个vaddr都测下
		TEST_F(TestHbMemGetBufAndType, graph_buf_vaddr) {
			setup_alloc(1, 0, 1, 0, 0);
			for (int32_t i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_buf_info, &graph_buf_info, &buf_group_info), 0);
			}
			teardown_alloc(1, 0, 1, 0, 0);
		}

		//graph_buf，入参vaddr正常测试，值为graph_buf.vaddr + offest，flag不带HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF，
		TEST_F(TestHbMemGetBufAndType, graph_buf_vaddr_offset) {
			setup_alloc(1, 0, 1, 0, 0);
			for (int32_t i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i] + 1, &type, &com_buf_info, &graph_buf_info, &buf_group_info), 0);
			}
			teardown_alloc(1, 0, 1, 0, 0);
		}

		//graph_buf，入参type异常测试，值为NULL
		TEST_F(TestHbMemGetBufAndType, graph_buf_type_null) {
			setup_alloc(1, 0, 1, 0, 0);
			for (int32_t i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], NULL, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_INVALID_PARAMS);
			}
			teardown_alloc(1, 0, 1, 0, 0);
		}

		//graph_buf，入参com_buf异常测试，值为NULL
		TEST_F(TestHbMemGetBufAndType, graph_buf_com_buf_null) {
			setup_alloc(1, 0, 1, 0, 0);
			for (int32_t i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, NULL, &graph_buf_info, &buf_group_info), HB_MEM_ERR_INVALID_PARAMS);
			}
			teardown_alloc(1, 0, 1, 0, 0);
		}

		//graph_buf，入参graph_buf异常测试，值为NULL
		TEST_F(TestHbMemGetBufAndType, graph_buf_graph_buf_null) {
			setup_alloc(1, 0, 1, 0, 0);
			for (int32_t i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_buf_info, NULL, &buf_group_info), HB_MEM_ERR_INVALID_PARAMS);
			}
			teardown_alloc(1, 0, 1, 0, 0);
		}

		//graph_buf，入参graph_group异常测试，值为NULL
		TEST_F(TestHbMemGetBufAndType, graph_buf_graph_group_null) {
			setup_alloc(1, 0, 1, 0, 0);
			for (int32_t i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_buf_info, &graph_buf_info, NULL), HB_MEM_ERR_INVALID_PARAMS);
			}
			teardown_alloc(1, 0, 1, 0, 0);
		}

		//share_pool_buf，入参vaddr正常测试，值为share_pool_buf.vaddr
		TEST_F(TestHbMemGetBufAndType, share_pool_buf_vaddr) {
			setup_alloc(1, 0, 0, 0, 1);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_buf_info, &graph_buf_info, &buf_group_info), 0);
			teardown_alloc(1, 0, 0, 0, 1);
		}
		
		//share_pool_buf，入参vaddr正常测试，值为share_pool_buf.vaddr + offest
		TEST_F(TestHbMemGetBufAndType, share_pool_buf_vaddr_offset) {
			setup_alloc(1, 0, 0, 0, 1);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr + 1, &type, &com_buf_info, &graph_buf_info, &buf_group_info), 0);
			teardown_alloc(1, 0, 0, 0, 1);
		}

		//share_pool_buf，入参type异常测试，值为NULL
		TEST_F(TestHbMemGetBufAndType, share_pool_buf_type_null) {
			setup_alloc(1, 0, 0, 0, 1);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, NULL, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc(1, 0, 0, 0, 1);
		}

		//share_pool_buf，入参com_buf异常测试，值为NULL
		TEST_F(TestHbMemGetBufAndType, share_pool_buf_com_buf_null) {
			setup_alloc(1, 0, 0, 0, 1);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, NULL, &graph_buf_info, &buf_group_info), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc(1, 0, 0, 0, 1);
		}

		//share_pool_buf，入参graph_buf异常测试，值为NULL
		TEST_F(TestHbMemGetBufAndType, share_pool_buf_graph_buf_null) {
			setup_alloc(1, 0, 0, 0, 1);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_buf_info, NULL, &buf_group_info), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc(1, 0, 0, 0, 1);
		}

		//share_pool_buf，入参graph_group异常测试，值为NULL
		TEST_F(TestHbMemGetBufAndType, share_pool_buf_graph_group_null) {
			setup_alloc(1, 0, 0, 0, 1);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_buf_info, &graph_buf_info, NULL), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc(1, 0, 0, 0, 1);
		}

		//graph_buf_group，入参vaddr正常测试，值为graph_buf_group.vaddr，所有的buf都需要测试plane_cnt个vaddr
		TEST_F(TestHbMemGetBufAndType, graph_group_vaddr) {
			setup_alloc(1, 0, 0, 1, 0);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf_group.graph_group[i].virt_addr[0], &type, &com_buf_info, &graph_buf_info, &buf_group_info), 0);
				}
			}
			teardown_alloc(1, 0, 0, 1, 0);
		}

		//graph_buf_group，入参vaddr正常测试，值为graph_buf_group.vaddr + offest
		TEST_F(TestHbMemGetBufAndType, graph_group_vaddr_offset) {
			setup_alloc(1, 0, 0, 1, 0);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf_group.graph_group[i].virt_addr[0] + 1, &type, &com_buf_info, &graph_buf_info, &buf_group_info), 0);
				}
			}
			teardown_alloc(1, 0, 0, 1, 0);
		}

		//graph_buf_group，入参type异常测试，值为NULL
		TEST_F(TestHbMemGetBufAndType, graph_group_type_null) {
			setup_alloc(1, 0, 0, 1, 0);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf_group.graph_group[i].virt_addr[0], NULL, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			teardown_alloc(1, 0, 0, 1, 0);
		}

		//graph_buf_group，入参com_buf异常测试，值为NULL
		TEST_F(TestHbMemGetBufAndType, graph_group_com_buf_null) {
			setup_alloc(1, 0, 0, 1, 0);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf_group.graph_group[i].virt_addr[0], &type, NULL, &graph_buf_info, &buf_group_info), HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			teardown_alloc(1, 0, 0, 1, 0);
		}

		//graph_buf_group，入参graph_buf异常测试，值为NULL
		TEST_F(TestHbMemGetBufAndType, graph_group_graph_buf_null) {
			setup_alloc(1, 0, 0, 1, 0);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf_group.graph_group[i].virt_addr[0], &type, &com_buf_info, NULL, &buf_group_info), HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			teardown_alloc(1, 0, 0, 1, 0);
		}

		//graph_buf_group，入参graph_group异常测试，值为NULL
		TEST_F(TestHbMemGetBufAndType, graph_group_graph_group_null) {
			setup_alloc(1, 0, 0, 1, 0);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf_group.graph_group[i].virt_addr[0], &type, &com_buf_info, &graph_buf_info, NULL), HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			teardown_alloc(1, 0, 0, 1, 0);
		}

		//flow test
		//com_buf，流程调用，流程为：不open，直接get
		TEST_F(TestHbMemGetBufAndType, com_buf_no_open) {
			setup_alloc(0, 0, 0, 0, 0);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr(1, &type, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_MODULE_NOT_FOUND);
			teardown_alloc(0, 0, 0, 0, 0);
		}

		//com_buf，流程调用，流程为：不alloc，直接get
		TEST_F(TestHbMemGetBufAndType, com_buf_no_alloc) {
			setup_alloc(1, 0, 0, 0, 0);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc(1, 0, 0, 0, 0);
		}

		//com_buf，流程调用，流程为：连续get多次
		TEST_F(TestHbMemGetBufAndType, com_buf_multi_get) {
			hb_mem_common_buf_t com_buf_info2 = {0, };
			hb_mem_graphic_buf_t graph_buf_info2 = {0, };
			hb_mem_graphic_buf_group_t buf_group_info2 = {0, };

			setup_alloc(1, 1, 0, 0, 0);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_buf_info, &graph_buf_info, &buf_group_info), 0);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_buf_info2, &graph_buf_info2, &buf_group_info2), 0);
			teardown_alloc(1, 1, 0, 0, 0);
		}

		//com_buf，流程调用，流程为：free之后get
		TEST_F(TestHbMemGetBufAndType, com_buf_after_free) {
			setup_alloc(1, 1, 0, 0, 0);
			teardown_alloc(0, 1, 0, 0, 0);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_INVALID_VADDR);
			teardown_alloc(1, 0, 0, 0, 0);
		}

		//com_buf，流程调用，流程为：close之后get
		TEST_F(TestHbMemGetBufAndType, com_buf_after_close) {
			setup_alloc(1, 1, 0, 0, 0);
			teardown_alloc(1, 1, 0, 0, 0);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_MODULE_NOT_FOUND);
		}

		//graph_buf，流程调用，流程为：不open，直接get
		TEST_F(TestHbMemGetBufAndType, graph_buf_no_open) {
			setup_alloc(0, 0, 0, 0, 0);
			for (int32_t i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_MODULE_NOT_FOUND);
			}
			teardown_alloc(0, 0, 0, 0, 0);
		}

		//graph_buf，流程调用，流程为：不alloc，直接get
		TEST_F(TestHbMemGetBufAndType, graph_buf_no_alloc) {
			setup_alloc(1, 0, 0, 0, 0);
			for (int32_t i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_INVALID_PARAMS);
			}
			teardown_alloc(1, 0, 0, 0, 0);
		}

		//graph_buf，流程调用，流程为：连续get多次
		TEST_F(TestHbMemGetBufAndType, graph_buf_multi_get) {
			hb_mem_common_buf_t com_buf_info2 = {0, };
			hb_mem_graphic_buf_t graph_buf_info2 = {0, };
			hb_mem_graphic_buf_group_t buf_group_info2 = {0, };

			setup_alloc(1, 0, 1, 0, 0);
			for (int32_t i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_buf_info, &graph_buf_info, &buf_group_info), 0);
				EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_buf_info2, &graph_buf_info2, &buf_group_info2), 0);
			}
			teardown_alloc(1, 0, 1, 0, 0);
		}

		//graph_buf，流程调用，流程为：free之后get
		TEST_F(TestHbMemGetBufAndType, graph_buf_after_free) {
			setup_alloc(1, 0, 1, 0, 0);
			teardown_alloc(0, 0, 1, 0, 0);
			for (int32_t i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_INVALID_VADDR);
			}
			teardown_alloc(1, 0, 0, 0, 0);
		}

		//graph_buf，流程调用，流程为：close之后get
		TEST_F(TestHbMemGetBufAndType, graph_buf_after_close) {
			setup_alloc(1, 0, 1, 0, 0);
			teardown_alloc(1, 0, 1, 0, 0);
			for (int32_t i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf.virt_addr[i], &type, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_MODULE_NOT_FOUND);
			}
		}

		//share_pool_buf，流程调用，流程为：不open，直接get
		TEST_F(TestHbMemGetBufAndType, share_pool_buf_no_open) {
			setup_alloc(0, 0, 0, 0, 0);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr(1, &type, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_MODULE_NOT_FOUND);
			teardown_alloc(0, 0, 0, 0, 0);
		}

		//share_pool_buf，流程调用，流程为：不alloc，直接get
		TEST_F(TestHbMemGetBufAndType, share_pool_buf_no_alloc) {
			setup_alloc(1, 0, 0, 0, 0);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_INVALID_PARAMS);
			teardown_alloc(1, 0, 0, 0, 0);
		}

		//share_pool_buf，流程调用，流程为：连续get多次
		TEST_F(TestHbMemGetBufAndType, share_pool_buf_multi_get) {
			hb_mem_common_buf_t com_buf_info2 = {0, };
			hb_mem_graphic_buf_t graph_buf_info2 = {0, };
			hb_mem_graphic_buf_group_t buf_group_info2 = {0, };

			setup_alloc(1, 0, 0, 0, 1);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_buf_info, &graph_buf_info, &buf_group_info), 0);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_buf_info2, &graph_buf_info2, &buf_group_info2), 0);
			teardown_alloc(1, 0, 0, 0, 1);
		}

		//share_pool_buf，流程调用，流程为：free之后get
		TEST_F(TestHbMemGetBufAndType, share_pool_buf_after_free) {
			setup_alloc(1, 0, 0, 0, 1);
			teardown_alloc(0, 0, 0, 0, 1);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_INVALID_VADDR);
			teardown_alloc(1, 0, 0, 0, 0);
		}

		//share_pool_buf，流程调用，流程为：close之后get
		TEST_F(TestHbMemGetBufAndType, share_pool_buf_after_close) {
			setup_alloc(1, 0, 0, 0, 1);
			teardown_alloc(1, 0, 0, 0, 1);
			EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)com_buf.virt_addr, &type, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_MODULE_NOT_FOUND);
		}

		//graph_buf_group，流程调用，流程为：不open，直接get
		TEST_F(TestHbMemGetBufAndType, graph_group_no_open) {
			setup_alloc(0, 0, 0, 0, 0);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr(1, &type, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
			teardown_alloc(0, 0, 0, 0, 0);
		}

		//graph_buf_group，流程调用，流程为：不alloc，直接get
		TEST_F(TestHbMemGetBufAndType, graph_group_no_alloc) {
			setup_alloc(1, 0, 0, 0, 0);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf_group.graph_group[i].virt_addr[0], &type, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			teardown_alloc(1, 0, 0, 0, 0);
		}

		//graph_buf_group，流程调用，流程为：连续get多次
		TEST_F(TestHbMemGetBufAndType, graph_group_no_multi_get) {
			hb_mem_common_buf_t com_buf_info2 = {0, };
			hb_mem_graphic_buf_t graph_buf_info2 = {0, };
			hb_mem_graphic_buf_group_t buf_group_info2 = {0, };

			setup_alloc(1, 0, 0, 1, 0);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf_group.graph_group[i].virt_addr[0], &type, &com_buf_info, &graph_buf_info, &buf_group_info), 0);
					EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf_group.graph_group[i].virt_addr[0], &type, &com_buf_info2, &graph_buf_info2, &buf_group_info2), 0);
				}
			}
			teardown_alloc(1, 0, 0, 1, 0);
		}

		//graph_buf_group，流程调用，流程为：free之后get
		TEST_F(TestHbMemGetBufAndType, graph_group_after_free) {
			setup_alloc(1, 0, 0, 1, 0);
			teardown_alloc(0, 0, 0, 1, 0);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf_group.graph_group[i].virt_addr[0], &type, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_INVALID_VADDR);
				}
			}
			teardown_alloc(1, 0, 0, 0, 0);
		}

		//graph_buf_group，流程调用，流程为：close之后get
		TEST_F(TestHbMemGetBufAndType, graph_group_after_close) {
			setup_alloc(1, 0, 0, 1, 0);
			teardown_alloc(1, 0, 0, 1, 0);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					EXPECT_EQ(hb_mem_get_buf_and_type_with_vaddr((uint64_t)graph_buf_group.graph_group[i].virt_addr[0], &type, &com_buf_info, &graph_buf_info, &buf_group_info), HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}
	}
}