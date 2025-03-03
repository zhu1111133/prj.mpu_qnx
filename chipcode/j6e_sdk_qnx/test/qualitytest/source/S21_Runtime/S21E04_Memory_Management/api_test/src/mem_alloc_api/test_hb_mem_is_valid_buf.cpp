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
		class TestHbMemIsValidBuf: public :: testing::Test{
		protected:
			TestHbMemIsValidBuf(){
			// You can do set-up work for each test here.
			}
			~TestHbMemIsValidBuf(){
			// You can do clean-up work that doesn't throw exceptions here.
			}

			int32_t w = 1920, h = 1080; 
			int32_t format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			uint64_t size = 1024 * 4; 
			uint64_t virt_addr = 0, test_size = 0, total_size = 0;
			int32_t fd = 0;
			int32_t valid = 0;
			uint64_t offset = 0; 
			uint64_t offset_size = 1;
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

		// Tests for hb_mem_is_valid_buf
		//com_buf，入参addr正常测试，值为正常alloc分配的地址
		TEST_F(TestHbMemIsValidBuf, hbmem_is_valid_buf_com_buf){
			printf("hbmem_is_valid_buf_com_buf");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, com_buf.size, &valid), 0);
			EXPECT_EQ(valid, 1);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf，入参addr正常测试，值为vaddr+offest
		TEST_F(TestHbMemIsValidBuf, hbmem_is_valid_buf_com_buf_virt_addr_offset){
			printf("hbmem_is_valid_buf_com_buf_virt_addr_offset");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr + 1, com_buf.size - 1, &valid), 0);
			EXPECT_EQ(valid, 1);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf，入参addr异常测试，值为非正常alloc分配的地址
		TEST_F(TestHbMemIsValidBuf, hbmem_is_valid_buf_com_buf_virt_addr__1){
			printf("hbmem_is_valid_buf_com_buf_virt_addr__1");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr - 1, com_buf.size, &valid), HB_MEM_ERR_INVALID_VADDR);
			EXPECT_EQ(valid, 0);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf，入参addr异常测试，值为NULL
		TEST_F(TestHbMemIsValidBuf, hbmem_is_valid_buf_com_buf_virt_addr_NULL){
			printf("hbmem_is_valid_buf_com_buf_virt_addr_NULL");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)NULL, com_buf.size, &valid), HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(valid, 0);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf，入参size异常测试，值为0
		TEST_F(TestHbMemIsValidBuf, hbmem_is_valid_buf_com_buf_size_0){
			printf("hbmem_is_valid_buf_com_buf_size_0");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, 0, &valid), HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(valid, 0);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf，入参size异常测试，值为size+addr > malloc(length
		TEST_F(TestHbMemIsValidBuf, hbmem_is_valid_buf_com_buf_virt_addr_size_gt_length){
			printf("hbmem_is_valid_buf_com_buf_virt_addr_size_gt_length");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr + com_buf.size, 1, &valid), HB_MEM_ERR_INVALID_VADDR);
			EXPECT_EQ(valid, 0);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf，入参valid正常测试，值为NULL
		TEST_F(TestHbMemIsValidBuf, hbmem_is_valid_buf_valid_null){
			printf("hbmem_is_valid_buf_valid_null");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, com_buf.size, NULL), HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		TEST_F(TestHbMemIsValidBuf, hbmem_is_valid_buf_graph_buf_size_0){
			printf("hbmem_is_valid_buf_graph_buf_size_0");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			for (int i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i], 0, &valid), HB_MEM_ERR_INVALID_PARAMS);
				EXPECT_EQ(valid, 0);
			}
			EXPECT_EQ(valid, 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		TEST_F(TestHbMemIsValidBuf, hbmem_is_valid_buf_graph_buf_virt_addr_NULL){
			printf("hbmem_is_valid_buf_graph_buf_virt_addr_NULL");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			for (int i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)NULL, graph_buf.size[i], &valid), HB_MEM_ERR_INVALID_PARAMS);
				EXPECT_EQ(valid, 0);
			}
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参addr正常测试，plane个vaddr都需要测试，值为正常alloc分配的地址
		TEST_F(TestHbMemIsValidBuf, hbmem_is_valid_buf_graph_buf){
			printf("hbmem_is_valid_buf_graph_buf");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			total_size = graph_buf.size[0] + graph_buf.size[1] + graph_buf.size[2];
			for (int i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i], graph_buf.size[i], &valid), 0);
				EXPECT_EQ(valid, 1);
			}
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参addr正常测试，plane个vaddr都需要测试，值为vaddr+offest
		TEST_F(TestHbMemIsValidBuf, hbmem_is_valid_buf_graph_buf_virt_addr_offset){
			printf("hbmem_is_valid_buf_graph_buf_virt_addr_offset");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			total_size = graph_buf.size[0] + graph_buf.size[1] + graph_buf.size[2];
			for (int i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i] + (1024UL * 1024UL * 1024UL), graph_buf.size[i], &valid), HB_MEM_ERR_INVALID_VADDR);
				EXPECT_EQ(valid, 0);
			}
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参addr异常测试，值为非正常alloc分配的地址
		TEST_F(TestHbMemIsValidBuf, hbmem_is_valid_buf_graph_buf_virt_addr__1){
			printf("hbmem_is_valid_buf_graph_buf_virt_addr__1");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			for (int i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i] - 1, graph_buf.size[i] - 1, &valid), HB_MEM_ERR_INVALID_VADDR);
				EXPECT_EQ(valid, 0);
			}
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参size异常测试，值为size+addr > malloc(length
		TEST_F(TestHbMemIsValidBuf, hbmem_is_valid_buf_graph_buf_virt_addr_size_gt_length){
			printf("hbmem_is_valid_buf_graph_buf_virt_addr_size_gt_length");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			for (int i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[i] + graph_buf.size[i] + 1, 1, &valid), HB_MEM_ERR_INVALID_VADDR);
				EXPECT_EQ(valid, 0);
			}
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//flow test
		//流程调用，流程为：不open,直接valid
		TEST_F(TestHbMemIsValidBuf,hbmem_noopen_valid){
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, size, &valid), HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[m_j], size, &valid), HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}

		//流程调用，流程为：不alloc,直接valid
		TEST_F(TestHbMemIsValidBuf,hbmem_noalloc_valid){
			setup_alloc(1,0);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, size, &valid), HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[m_j], size, &valid), 0);
				}
			}
			teardown_alloc(1,0);
		}

		//流程调用，流程为：连续valid多次
		TEST_F(TestHbMemIsValidBuf,hbmem_alloc_valid_count){
			setup_alloc(1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, size, &valid), 0);
				EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, size, &valid), 0);
				EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, size, &valid), 0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[m_j], size, &valid), 0);
					EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[m_j], size, &valid), 0);
					EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[m_j], size, &valid), 0);
				}
			}
			teardown_alloc(1,1);
		}

		//流程调用，流程为：free以后valid
		TEST_F(TestHbMemIsValidBuf,hbmem_free_valid){
			setup_alloc(1,1);
			teardown_alloc(0,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, size, &valid), HB_MEM_ERR_INVALID_VADDR);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[m_j], size, &valid), HB_MEM_ERR_INVALID_VADDR);
				}
			}
			teardown_alloc(1,0);
		}

		//流程调用，流程为：close后valid
		TEST_F(TestHbMemIsValidBuf,hbmem_close_valid){
			setup_alloc(1,1);
			teardown_alloc(1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)com_buf.virt_addr, size, &valid), HB_MEM_ERR_MODULE_NOT_FOUND);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_is_valid_buf((uint64_t)graph_buf.virt_addr[m_j], size, &valid), HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}
	}
}

