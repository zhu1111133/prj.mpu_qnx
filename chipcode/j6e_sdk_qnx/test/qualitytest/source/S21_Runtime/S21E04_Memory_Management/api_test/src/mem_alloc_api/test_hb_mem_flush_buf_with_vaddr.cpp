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
		class TestHbMemFlushBufWithVaddr: public :: testing::Test{
		protected:
			TestHbMemFlushBufWithVaddr(){
			// You can do set-up work for each test here.
			}
			~TestHbMemFlushBufWithVaddr(){
			// You can do clean-up work that doesn't throw exceptions here.
			}

			int32_t w = 1920, h = 1080; 
			int32_t format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			uint64_t size = 1024 * 4; 
			uint64_t virt_addr = 1;
			uint64_t test_size = 0;
			uint64_t offset_size = 1;
			int64_t out_flags = 0;
			int32_t fd = 0;
			int32_t hbmem_num = 10;
			hb_mem_common_buf_t com_buf = {0, };
			hb_mem_graphic_buf_t graph_buf = {0, };

			void setup_alloc(uint32_t m_open,uint32_t m_alloc){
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
		// Tests for hb_mem_flush_buf_with_vaddr

		//com_buf，入参addr正常测试，值为alloc分配的地址
		TEST_F(TestHbMemFlushBufWithVaddr, hbmem_flush_buf_with_vaddr_com_buf){
			printf("hbmem_flush_buf_with_vaddr_com_buf");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, offset_size), 0);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf，入参addr正常测试，值为vaddr + offest
		TEST_F(TestHbMemFlushBufWithVaddr, hbmem_flush_buf_with_vaddr_com_buf_offset_virt_addr_size_lt_length){
			printf("hbmem_flush_buf_with_vaddr_com_buf_offset_virt_addr_size_lt_length");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr + test_size, offset_size), 0);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf，入参addr异常测试，值为非alloc分配的地址
		TEST_F(TestHbMemFlushBufWithVaddr, hbmem_flush_buf_with_vaddr_com_buf_offset_virt_addr_size_over_length){
			printf("hbmem_flush_buf_with_vaddr_com_buf_offset_virt_addr_size_over_length");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr + com_buf.size, offset_size), HB_MEM_ERR_INVALID_VADDR);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参addr正常测试，plane个vaddr都需要测试，值为alloc分配的地址
		TEST_F(TestHbMemFlushBufWithVaddr, hbmem_flush_buf_with_vaddr_graph_buf){
			printf("hbmem_flush_buf_with_vaddr_graph_buf");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			for (int i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i], offset_size), 0);
			}
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参addr正常测试，plane个vaddr都需要测试，值为vaddr + offest
		TEST_F(TestHbMemFlushBufWithVaddr, hbmem_flush_buf_with_vaddr_graph_buf_offset_virt_addr_size_lt_length){
			printf("hbmem_flush_buf_with_vaddr_graph_buf_offset_virt_addr_size_lt_length");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			for (int i = 0; i < graph_buf.plane_cnt; i++) {
				test_size = graph_buf.size[i] -1;
				EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i] + test_size, offset_size), 0);
			}
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参size异常测试，值为size+addr > alloc(length)
		TEST_F(TestHbMemFlushBufWithVaddr, hbmem_flush_buf_with_vaddr_graph_buf_offset_virt_addr_size_over_length){
			printf("hbmem_flush_buf_with_vaddr_graph_buf_offset_virt_addr_size_over_length");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			for (int i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i] + graph_buf.size[i], offset_size), HB_MEM_ERR_INVALID_VADDR);
			}
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//入参addr异常测试，值为NULL
		TEST_F(TestHbMemFlushBufWithVaddr, hbmem_flush_buf_with_vaddr_virt_addr_0){
			printf("hbmem_flush_buf_with_vaddr_virt_addr_0");
			virt_addr = 0;
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			EXPECT_EQ(hb_mem_flush_buf_with_vaddr(virt_addr, offset_size), HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		TEST_F(TestHbMemFlushBufWithVaddr, hbmem_flush_com_buf_with_vaddr_size_0){
			printf("hbmem_flush_com_buf_with_vaddr_size_0");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, 0), HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		TEST_F(TestHbMemFlushBufWithVaddr, hbmem_flush_com_buf_with_vaddr_virt_addr_0){
			printf("hbmem_flush_com_buf_with_vaddr_virt_addr_0");
			virt_addr = 0;
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_flush_buf_with_vaddr(virt_addr, offset_size), HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		TEST_F(TestHbMemFlushBufWithVaddr, hbmem_flush_com_buf_with_vaddr_offset_virt_addr_size_eq_length){
			printf("hbmem_flush_com_buf_with_vaddr_offset_virt_addr_size_eq_length");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr + com_buf.size,
				offset_size), HB_MEM_ERR_INVALID_VADDR);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//入参addr异常测试，值为非alloc分配的地址
		TEST_F(TestHbMemFlushBufWithVaddr, hbmem_flush_buf_with_vaddr_virt_addr_inval){
			printf("hbmem_flush_buf_with_vaddr_virt_addr_inval");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			EXPECT_EQ(hb_mem_flush_buf_with_vaddr(virt_addr, offset_size), HB_MEM_ERR_INVALID_VADDR);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//
		TEST_F(TestHbMemFlushBufWithVaddr, hbmem_flush_buf_with_vaddr_offset_virt_addr_size_eq_length){
			printf("hbmem_flush_buf_with_vaddr_offset_virt_addr_size_eq_length");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			for (int i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i] + graph_buf.size[i], 
					offset_size), HB_MEM_ERR_INVALID_VADDR);
			}
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参size异常测试，值为0
		TEST_F(TestHbMemFlushBufWithVaddr, hbmem_flush_buf_with_vaddr_offset_size_0){
			printf("hbmem_flush_buf_with_vaddr_offset_size_0");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			for (int i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i], 0), HB_MEM_ERR_INVALID_PARAMS);
			}
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//flow test

		//流程调用，流程为：不open,直接flush
		TEST_F(TestHbMemFlushBufWithVaddr,hbmem_noopen_flush){
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, size), HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[m_j], size), HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}

		//流程调用，流程为：不alloc 直接flush
		TEST_F(TestHbMemFlushBufWithVaddr,hbmem_noalloc_flush){
			setup_alloc(1,0);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, size), HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[m_j], size), HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			teardown_alloc(1,0);
		}

		//流程调用，流程为：连续flush多次
		TEST_F(TestHbMemFlushBufWithVaddr,hbmem_alloc_flush_count){
			setup_alloc(1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, size), 0);
				EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, size), 0);
				EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, size), 0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[m_j], size), 0);
					EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[m_j], size), 0);
					EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[m_j], size), 0);
				}
			}
			teardown_alloc(1,1);
		}

		//流程调用，流程为：free后flush
		TEST_F(TestHbMemFlushBufWithVaddr,hbmem_free_flush){
			setup_alloc(1,1);
			teardown_alloc(0,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, size), HB_MEM_ERR_INVALID_VADDR);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
				EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[m_j], size), HB_MEM_ERR_INVALID_VADDR);
				}
			}
			teardown_alloc(1,0);
		}

		//流程调用，流程为：close后flush
		TEST_F(TestHbMemFlushBufWithVaddr,hbmem_close_flush){
			setup_alloc(1,1);
			teardown_alloc(1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)com_buf.virt_addr, size), HB_MEM_ERR_MODULE_NOT_FOUND);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
				EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)graph_buf.virt_addr[m_j], size), HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}

	}
}