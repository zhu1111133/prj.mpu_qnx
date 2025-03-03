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
		class TestHbMemFreeBufWithVaddr: public :: testing::Test{
		protected:
			TestHbMemFreeBufWithVaddr(){
			// You can do set-up work for each test here.
			}
			~TestHbMemFreeBufWithVaddr(){
			// You can do clean-up work that doesn't throw exceptions here.
			}

			int32_t w = 1920, h = 1080; 
			int32_t format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
			uint64_t size = 4 * 1024 * 1024;
			int64_t flag = HB_MEM_USAGE_CPU_READ_OFTEN;
			hb_mem_common_buf_t com_buf = {0, };
			hb_mem_common_buf_t info = {0, };
			hb_mem_graphic_buf_t graph_buf = {0, };
			int32_t fd = 0;
			int32_t share_id = 0;
			int64_t flags = 0;
			uint64_t virt_addr = 1;
			uint8_t *phys_addr = NULL;
			uint64_t offset = 0;
			int32_t hbmem_num = 10;

			void setup_alloc(uint32_t m_open, uint32_t m_alloc){
				if (m_open == 1){
					EXPECT_EQ(hb_mem_module_open(),0);
				}
				if (m_alloc == 1){
					if(strcmp(mHbmemBufFlag,"com") == 0){
						EXPECT_EQ(hb_mem_alloc_com_buf(size, HB_MEM_USAGE_CACHED, &com_buf), 0);
					}
					else if(strcmp(mHbmemBufFlag,"graph") == 0){
						EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
					}
				}
			}

			void teardown_alloc(uint32_t m_close, uint32_t m_alloc_free){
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
		// Tests for hbmem_free_buf_with_vaddr
		//com_buf，入参vaddr正常测试，值为alloc分配的地址
		TEST_F(TestHbMemFreeBufWithVaddr, hbmem_free_buf_with_vaddr_com_buf_normal){
			printf("hbmem_free_buf_with_vaddr_com_buf_normal");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)com_buf.virt_addr), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf，入参vaddr正常测试，值为vaddr + offest
		TEST_F(TestHbMemFreeBufWithVaddr, hbmem_free_buf_with_vaddr_com_buf_eq_size_1){
			printf("hbmem_free_buf_with_vaddr_com_buf_eq_size_1");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)com_buf.virt_addr + 1), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参vaddr正常测试，值为alloc分配的地址
		TEST_F(TestHbMemFreeBufWithVaddr, hbmem_free_buf_with_vaddr_graph_buf_normal){
			printf("hbmem_free_buf_with_vaddr_graph_buf_normal");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参vaddr正常测试，值为alloc分配的地址
		TEST_F(TestHbMemFreeBufWithVaddr, hbmem_free_buf_with_vaddr_graph_buf_eq_size_1){
			printf("hbmem_free_buf_with_vaddr_graph_buf_eq_size_1");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0] + 1), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//入参vaddr异常测试，值为非alloc分配的地址
		TEST_F(TestHbMemFreeBufWithVaddr, hbmem_free_buf_with_vaddr_lt_virt_addr){
			printf("hbmem_free_buf_with_vaddr_com_buf_lt_virt_addr");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)com_buf.virt_addr - 1), HB_MEM_ERR_INVALID_VADDR);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//入参vaddr异常测试，值为NULL
		TEST_F(TestHbMemFreeBufWithVaddr, hbmem_free_buf_with_vaddr_0){
			printf("hbmem_free_buf_with_vaddr_0");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr(0), HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		TEST_F(TestHbMemFreeBufWithVaddr, hbmem_free_graph_buf_with_vaddr_0){
			printf("hbmem_free_graph_buf_with_vaddr_0");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			EXPECT_EQ(hb_mem_free_buf_with_vaddr(0), HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}


		//flow test
		//流程调用，流程为：不open,直接free
		TEST_F(TestHbMemFreeBufWithVaddr,hbmem_noopen_free){
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)com_buf.virt_addr), HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_buf.virt_addr[m_j]), HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}

		//流程调用，流程为：不alloc 直接free
		TEST_F(TestHbMemFreeBufWithVaddr,hbmem_noalloc_free){
			setup_alloc(1,0);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)com_buf.virt_addr), HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_buf.virt_addr[m_j]), 0);
				}
			}
			teardown_alloc(1,0);
		}

		//流程调用，流程为：连续free多次
		TEST_F(TestHbMemFreeBufWithVaddr,hbmem_alloc_free_count){
			setup_alloc(1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)com_buf.virt_addr), 0);
				EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)com_buf.virt_addr), HB_MEM_ERR_INVALID_VADDR);
				EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)com_buf.virt_addr), HB_MEM_ERR_INVALID_VADDR);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0]), 0);
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_buf.virt_addr[m_j]), HB_MEM_ERR_INVALID_VADDR);
					EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_buf.virt_addr[m_j]), HB_MEM_ERR_INVALID_VADDR);
				}
			}
			teardown_alloc(1, 0);
		}

		//流程调用，流程为：close后free
		TEST_F(TestHbMemFreeBufWithVaddr,hbmem_close_free){
			setup_alloc(1,1);
			teardown_alloc(1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)com_buf.virt_addr), HB_MEM_ERR_MODULE_NOT_FOUND);
				//EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, size), HB_MEM_ERR_MODULE_NOT_FOUND);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					//EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[m_j], size), HB_MEM_ERR_MODULE_NOT_FOUND);
					EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)graph_buf.virt_addr[m_j]), HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}

	}
}