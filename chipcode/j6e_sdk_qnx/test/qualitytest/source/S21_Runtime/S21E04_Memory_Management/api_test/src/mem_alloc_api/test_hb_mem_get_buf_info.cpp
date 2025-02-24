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
		class TestHbMemGetBufInfo: public :: testing::Test{
		protected:
			TestHbMemGetBufInfo(){
			// You can do set-up work for each test here.
			}
			~TestHbMemGetBufInfo(){
			// You can do clean-up work that doesn't throw exceptions here.
			}

			int32_t w = 1920, h = 1080; 
			int32_t format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			uint64_t size = 1024 * 4; 
			uint64_t virt_addr = 1;
			uint64_t test_size = 0, start_virt = 0, total_size = 0;
			int64_t out_flags = 0;
			int64_t info_flags = 0;
			int32_t fd = 0;
			hb_mem_common_buf_t com_buf = {0, };
			hb_mem_graphic_buf_t graph_buf = {0, };
			int32_t hbmem_num = 10;

			void setup_alloc(uint32_t m_open,uint32_t m_alloc){
				if (m_open == 1){
					EXPECT_EQ(hb_mem_module_open(),0);
				}
				if (m_alloc == 1){
					if(strcmp(mHbmemBufFlag,"com") == 0){
						EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
					}
					else if(strcmp(mHbmemBufFlag,"graph") == 0){
						EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
					}
				}
			}

			void teardown_alloc(uint32_t m_close,uint32_t m_alloc_free){
				if (m_alloc_free == 1){
					if(strcmp(mHbmemBufFlag,"com") == 0){
						EXPECT_EQ(hb_mem_free_buf(com_buf.fd),0);
					}
					else if(strcmp(mHbmemBufFlag,"graph") == 0){
						EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]),0);
					}
				}
				if (m_close == 1){
					EXPECT_EQ(hb_mem_module_close(), 0);
				}
			}
		};

		//parameter test
		// Tests for hb_mem_get_buf_info
		//com_buf，入参addr正常测试，值为alloc分配的地址，结果对比时否为分配的start,size,flags
		TEST_F(TestHbMemGetBufInfo, hbmem_get_buf_info_com_buf){
			printf("hbmem_get_buf_info_com_buf");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start_virt, &total_size, &out_flags), 0);
			EXPECT_EQ(start_virt, (uint64_t)com_buf.virt_addr);
			EXPECT_EQ(total_size, com_buf.size);
			EXPECT_EQ(out_flags, com_buf.flags);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf，入参addr正常测试，值为vaddr + offest
		TEST_F(TestHbMemGetBufInfo, hbmem_get_buf_info_com_buf_vaddr_size){
			printf("hbmem_get_buf_info_com_buf_vaddr_size");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr + 1, &start_virt, &total_size, &out_flags), 0);
			EXPECT_EQ(start_virt, (uint64_t)com_buf.virt_addr);
			EXPECT_EQ(total_size, com_buf.size);
			EXPECT_EQ(out_flags, com_buf.flags);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf，入参addr异常测试，值为非alloc分配的地址
		TEST_F(TestHbMemGetBufInfo, hbmem_get_buf_info_virt_addr_inval){
			printf("hbmem_get_buf_info_virt_addr_inval");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_info(virt_addr, &start_virt, &total_size, &out_flags), HB_MEM_ERR_INVALID_VADDR);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf，入参addr异常测试，值为NULL
		TEST_F(TestHbMemGetBufInfo, hbmem_get_buf_info_com_buf_virt_addr_0){
			printf("hbmem_get_buf_info_virt_addr_0");
			virt_addr = 0;
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_info(0ULL, &start_virt, &total_size, &out_flags), HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		TEST_F(TestHbMemGetBufInfo, hbmem_get_graph_buf_info_virt_addr_0){
			printf("hbmem_get_graph_buf_info_virt_addr_0");
			virt_addr = 0;
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_info(virt_addr, &start_virt, &total_size, &out_flags), HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf，入参start异常测试，值为NULL
		TEST_F(TestHbMemGetBufInfo, hbmem_get_buf_info_com_buf_start_null){
			printf("hbmem_get_buf_info_start_null");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, NULL, &total_size,
				&out_flags), HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf，入参size异常测试，值为NULL
		TEST_F(TestHbMemGetBufInfo, hbmem_get_buf_info_com_buf_size_null){
			printf("hbmem_get_buf_info_start_null");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start_virt, NULL,
				&out_flags), HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf，入参flags异常测试，值为NULL
		TEST_F(TestHbMemGetBufInfo, hbmem_get_buf_info_com_buf_flag_null){
			printf("hbmem_get_buf_info_start_null");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start_virt, &total_size,
				NULL), HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参start异常测试，值为NULL
		TEST_F(TestHbMemGetBufInfo, hbmem_get_buf_info_start_null){
			printf("hbmem_get_buf_info_start_null");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			for (int i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i], NULL, &total_size,
					&out_flags), HB_MEM_ERR_INVALID_PARAMS);
			}
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参size异常测试，值为NULL
		TEST_F(TestHbMemGetBufInfo, hbmem_get_buf_info_size_null){
			printf("hbmem_get_buf_info_size_null");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			for (int i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i], &start_virt, NULL,
					&out_flags), HB_MEM_ERR_INVALID_PARAMS);
			}
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参flags异常测试，值为NULL
		TEST_F(TestHbMemGetBufInfo, hbmem_get_buf_info_flags_null){
			printf("hbmem_get_buf_info_flags_null");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			for (int i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i], &start_virt, &total_size,
					NULL), HB_MEM_ERR_INVALID_PARAMS);
			}
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参addr正常测试，plane个vaddr都需要测试，值为alloc分配的地址,结果对比时否为分配的start,size,flags
		TEST_F(TestHbMemGetBufInfo, hbmem_get_buf_info_graph_buf){
			printf("hbmem_get_buf_info_graph_buf");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			for (int i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i], &start_virt, &total_size, &out_flags), 0);
				EXPECT_EQ(start_virt, (uint64_t)graph_buf.virt_addr[i]);
				EXPECT_EQ(total_size, graph_buf.size[i]);
				EXPECT_EQ(out_flags, graph_buf.flags);
			}
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参addr正常测试，plane个vaddr都需要测试，值为vaddr + offest
		TEST_F(TestHbMemGetBufInfo, hbmem_get_buf_info_offset_virt_addr_size_eq_length){
			printf("hbmem_get_buf_info_offset_virt_addr_size_eq_length");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			for (int i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[i] + 1, &start_virt,
					&total_size, &out_flags), 0);
			}
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//flow test
		//流程调用，流程为：不open直接get
		TEST_F(TestHbMemGetBufInfo,hbmem_noopen_info){
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start_virt, &total_size, &info_flags), HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[m_j], &start_virt, &total_size, &info_flags), 0);
				}
			}
		}   

		//流程调用，流程为：不alloc直接get
		TEST_F(TestHbMemGetBufInfo,hbmem_noalloc_info){
			setup_alloc(1,0);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start_virt, &total_size, &info_flags), HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[m_j], &start_virt, &total_size, &info_flags), 0);
				}
			}
			teardown_alloc(1,0);
		}

		//流程调用，流程为：连续get多次
		TEST_F(TestHbMemGetBufInfo,hbmem_alloc_info_count){
			setup_alloc(1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start_virt, &total_size, &info_flags), 0);
				EXPECT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start_virt, &total_size, &info_flags), 0);
				EXPECT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start_virt, &total_size, &info_flags), 0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[m_j], &start_virt, &total_size, &info_flags), 0);
					EXPECT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[m_j], &start_virt, &total_size, &info_flags), 0);
					EXPECT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[m_j], &start_virt, &total_size, &info_flags), 0);
				}
			}
			teardown_alloc(1,1);
		}

		//流程调用，流程为：free后get
		TEST_F(TestHbMemGetBufInfo,hbmem_free_info){
			setup_alloc(1,1);
			teardown_alloc(0,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start_virt, &total_size, &info_flags), HB_MEM_ERR_INVALID_VADDR);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[m_j], &start_virt, &total_size, &info_flags), HB_MEM_ERR_INVALID_VADDR);
				}
			}
			teardown_alloc(1,0);
		}

		//流程调用，流程为：close后get
		TEST_F(TestHbMemGetBufInfo,hbmem_close_info){
			setup_alloc(1,1);
			teardown_alloc(1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_buf_info((uint64_t)com_buf.virt_addr, &start_virt, &total_size, &info_flags), HB_MEM_ERR_MODULE_NOT_FOUND);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_buf_info((uint64_t)graph_buf.virt_addr[m_j], &start_virt, &total_size, &info_flags), HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}
	}
}