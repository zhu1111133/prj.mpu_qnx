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
		class TestHbMemInvalidateBuf: public :: testing::Test{
		protected:
			TestHbMemInvalidateBuf(){
			// You can do set-up work for each test here.
			}
			~TestHbMemInvalidateBuf(){
			// You can do clean-up work that doesn't throw exceptions here.
			}

			int32_t w = 1920, h = 1080; 
			int32_t format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			uint64_t size = 1024 * 4; 
			int32_t fd = 0;
			uint64_t offset = 0; 
			uint64_t offset_size = size;
			hb_mem_common_buf_t com_buf = {0, };
			hb_mem_graphic_buf_t graph_buf = {0, };
			int32_t hbmem_num = 10;

			void TestMemInvalidateBuf_Combuf(int32_t fd, uint64_t offset, uint64_t offset_size, int32_t expect){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
				EXPECT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), expect);
				EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}

			void TestMemInvalidateBuf_Graphbuf(int32_t fd, uint64_t offset, uint64_t offset_size, int32_t expect){
				EXPECT_EQ(hb_mem_module_open(), 0);
				EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
				offset_size = graph_buf.size[0];
				EXPECT_EQ(hb_mem_invalidate_buf(graph_buf.fd[0], offset, offset_size), expect);
				EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
				EXPECT_EQ(hb_mem_module_close(), 0);
			}

			void setup_alloc(uint32_t m_open,uint32_t m_alloc) {
				if (m_open == 1){
					EXPECT_EQ(hb_mem_module_open(),0);
				}
				if (m_alloc == 1){
					if(strcmp(mHbmemBufFlag,"com") == 0){
						EXPECT_EQ(hb_mem_alloc_com_buf(size,HB_MEM_USAGE_CACHED , &com_buf), 0);
					}
					else if(strcmp(mHbmemBufFlag,"graph") == 0){
						EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, HB_MEM_USAGE_CACHED, stride, vstride, &graph_buf), 0);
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
		//com_buf，入参fd正常测试，值为有效描述符
		TEST_F(TestHbMemInvalidateBuf, hbmem_invalidate_buf_com_buf_fd_normal){
			printf("hbmem_invalidate_buf_com_buf_fd_normal");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), 0);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf，入参fd异常测试，值为无效描述符，<0
		TEST_F(TestHbMemInvalidateBuf, hbmem_invalidate_buf_fd__1){
			printf("hbmem_invalidate_buf_fd__1");
			fd = -1;
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_invalidate_buf(fd, offset, offset_size), HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf，入参fd异常测试，值为无效描述符，不是alooc所得的fd
		TEST_F(TestHbMemInvalidateBuf, hbmem_invalidate_buf_fd_inval){
			printf("hbmem_invalidate_buf_fd_inval");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_invalidate_buf(fd, offset, offset_size), HB_MEM_ERR_INVALID_FD);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf，入参szie异常测试，值为offset+size > length
		TEST_F(TestHbMemInvalidateBuf, hbmem_invalidate_buf_offset_size_over){
			printf("hbmem_invalidate_buf_offset_size_over");
			offset = 1;
			offset_size = size;
			TestMemInvalidateBuf_Combuf(fd, offset, offset_size, HB_MEM_ERR_INVALID_PARAMS);
		}

		//com_buf，入参szie异常测试，值为0
		TEST_F(TestHbMemInvalidateBuf, hbmem_invalidate_buf_size_0){
			printf("hbmem_invalidate_buf_size_0");
			TestMemInvalidateBuf_Combuf(fd, offset, 0, HB_MEM_ERR_INVALID_PARAMS);
		}

		//com_buf，入参szie和offest步进测试，offest 以128K步进测试，size大小固定128K
		TEST_F(TestHbMemInvalidateBuf, hbmem_invalid_buf_com_buf_range_offset){
			printf("hbmem_invalid_buf_com_buf_range_offset");
			size = 4 * 1024 * 1024;
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			offset_size = 128 * 1024;
			offset = 0;
			while (offset_size + offset < size) {
				EXPECT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, offset_size), 0);
				offset += 128 * 1024;
			}
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参fd正常测试，值为有效描述符，plane个fd都需要测试
		TEST_F(TestHbMemInvalidateBuf, hbmem_invalidate_buf_graph_buf_fd_normal){
			printf("hbmem_invalidate_buf_graph_buf_fd_normal");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, HB_MEM_USAGE_CACHED, stride, vstride, &graph_buf), 0);
			for (int32_t i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_invalidate_buf(graph_buf.fd[i], offset, graph_buf.size[i]), 0);
			}
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参szie异常测试，值为offset+size > length
		TEST_F(TestHbMemInvalidateBuf, hbmem_invalidate_buf_graph_buf_offset_size_over){
			printf("hbmem_invalidate_buf_graph_buf_fd_normal");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, HB_MEM_USAGE_CACHED, stride, vstride, &graph_buf), 0);
			offset = 1;
			for (int32_t i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_invalidate_buf(graph_buf.fd[i], offset, graph_buf.size[i]), HB_MEM_ERR_INVALID_PARAMS);
			}
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参szie异常测试，值为0
		TEST_F(TestHbMemInvalidateBuf, hbmem_invalidate_buf_graph_buf_offset_size_0){
			printf("hbmem_invalidate_buf_graph_buf_fd_normal");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, HB_MEM_USAGE_CACHED, stride, vstride, &graph_buf), 0);
			offset = 0;
			offset_size = 0;
			for (int32_t i = 0; i < graph_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_invalidate_buf(graph_buf.fd[i], offset, offset_size), HB_MEM_ERR_INVALID_PARAMS);
			}
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//flow test
		//流程调用，流程为：不open,直接invalidate
		TEST_F(TestHbMemInvalidateBuf,hbmem_noopen_invalidate){
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_invalidate_buf(fd, offset, size), HB_MEM_ERR_MODULE_NOT_FOUND);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_invalidate_buf(fd, offset, size), 0);
				}
			}
		}

		//流程调用，流程为：不alloc,直接invalidate
		TEST_F(TestHbMemInvalidateBuf,hbmem_noalloc_invalidate){
			setup_alloc(1,0);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_invalidate_buf(fd, offset, size), HB_MEM_ERR_INVALID_FD);    
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_invalidate_buf(fd, offset, size), HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
			teardown_alloc(1,0);
		}

		//流程调用，流程为：连续invalidate多次
		TEST_F(TestHbMemInvalidateBuf,hbmem_alloc_invalidate_count){
			setup_alloc(1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, size), 0);
				EXPECT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, size), 0);
				EXPECT_EQ(hb_mem_invalidate_buf(com_buf.fd, offset, size), 0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_invalidate_buf(graph_buf.fd[m_j], offset, size), 0);
					EXPECT_EQ(hb_mem_invalidate_buf(graph_buf.fd[m_j], offset, size), 0);
					EXPECT_EQ(hb_mem_invalidate_buf(graph_buf.fd[m_j], offset, size), 0);
				}
			}
			teardown_alloc(1,1);
		}

		//流程调用，流程为：free以后invalidate
		TEST_F(TestHbMemInvalidateBuf,hbmem_free_invalidate){
			setup_alloc(1,1);
			teardown_alloc(0,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_invalidate_buf(fd, offset, size), HB_MEM_ERR_INVALID_FD);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_invalidate_buf(fd, offset, size), HB_MEM_ERR_INVALID_FD);
				}
			}
			teardown_alloc(1,0);
		}

		//流程调用，流程为：close后invalidate
		TEST_F(TestHbMemInvalidateBuf,hbmem_close_invalidate){
			setup_alloc(1,1);
			teardown_alloc(1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_invalidate_buf(fd, offset, size), HB_MEM_ERR_MODULE_NOT_FOUND);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_invalidate_buf(fd, offset, size), HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}
	}
}
