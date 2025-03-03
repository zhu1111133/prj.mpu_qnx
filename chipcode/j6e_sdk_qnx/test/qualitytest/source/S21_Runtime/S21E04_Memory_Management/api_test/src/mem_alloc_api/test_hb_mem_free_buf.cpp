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
		class TestHbMemFreeBuf: public :: testing::Test{
		protected:
			TestHbMemFreeBuf(){
			// You can do set-up work for each test here.
			}
			~TestHbMemFreeBuf(){
			// You can do clean-up work that doesn't throw exceptions here.
			}

			int32_t w = 1920, h = 1080; 
			int32_t format = MEM_PIX_FMT_NV12; 
			int32_t stride = 1920, vstride = 1080;
			int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
			hb_mem_graphic_buf_t graph_buf = {0, };
			hb_mem_common_buf_t com_buf = {0, };
			int32_t planes = 0;
			size_t luma_size = 0, chroma_size = 0, total_size = 0;
			int32_t fd = 0;
			uint64_t size = 4*1024*1024;
			int32_t hbmem_num = 10;

			void compare_get_graphic_buf(hb_mem_graphic_buf_t *in_buf, hb_mem_graphic_buf_t *out_buf, int32_t planes){
				int32_t i = 0;
				EXPECT_EQ(in_buf->plane_cnt, out_buf->plane_cnt);
				EXPECT_EQ(in_buf->format, out_buf->format);
				EXPECT_EQ(in_buf->width, out_buf->width);
				EXPECT_EQ(in_buf->height, out_buf->height);
				EXPECT_EQ(in_buf->stride, out_buf->stride);
				EXPECT_EQ(in_buf->vstride, out_buf->vstride);
				EXPECT_EQ(in_buf->is_contig, out_buf->is_contig);
				EXPECT_EQ(in_buf->flags, out_buf->flags);
				for (i = 0; i < planes; i++) {
					EXPECT_EQ(in_buf->fd[i], out_buf->fd[i]);
					EXPECT_EQ(in_buf->share_id[i], out_buf->share_id[i]);
					EXPECT_EQ(in_buf->size[i], out_buf->size[i]);
					EXPECT_EQ(in_buf->virt_addr[i], out_buf->virt_addr[i]);
					EXPECT_EQ(in_buf->phys_addr[i], out_buf->phys_addr[i]);
				}
			}

			void setup_alloc(uint32_t m_open, uint32_t m_alloc){
				if (m_open == 1){
					EXPECT_EQ(hb_mem_module_open(),0);
				}
				if (m_alloc == 1){
					if(strcmp(mHbmemBufFlag,"com") == 0){
						EXPECT_EQ(hb_mem_alloc_com_buf(size,flags , &com_buf), 0);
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
		// Tests for hb_mem_free_buf
		//graph_buf，入参fd正常测试，值为有效描述符，plane个fd都需要测试
		TEST_F(TestHbMemFreeBuf, hbmem_free_buf_graph_buf_normal){
			printf("hbmem_free_buf_graph_buf_normal");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf，入参fd正常测试，值为有效描述符
		TEST_F(TestHbMemFreeBuf, hbmem_free_buf_com_buf_normal){
			printf("hbmem_free_buf_com_buf_normal");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf，入参fd异常测试，值为无效描述符，<0
		TEST_F(TestHbMemFreeBuf, hbmem_free_buf_fd__1){
			printf("hbmem_free_buf_fd__1");
			fd = -1;
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_free_buf(fd), HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//com_buf，入参fd异常测试，值为无效描述符，不是alloc所得的fd
		TEST_F(TestHbMemFreeBuf, hbmem_free_buf_fd_inval){
			printf("hbmem_free_buf_fd_inval");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			EXPECT_EQ(hb_mem_get_graph_buf(fd, &graph_buf), HB_MEM_ERR_INVALID_FD);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//flow test
		//流程调用，流程为：不open,直接free
		TEST_F(TestHbMemFreeBuf,hbmem_noopen_free){
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_free_buf(fd), HB_MEM_ERR_MODULE_NOT_FOUND);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_free_buf(fd), HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}

		//流程调用，流程为：不alloc 直接free
		TEST_F(TestHbMemFreeBuf,hbmem_noalloc_free){
			setup_alloc(1,0);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				//EXPECT_EQ(hb_mem_flush_buf(fd, offset, size), HB_MEM_ERR_INVALID_FD);
				EXPECT_EQ(hb_mem_free_buf(fd), HB_MEM_ERR_INVALID_FD);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_free_buf(fd), HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
			teardown_alloc(1,0);
		}

		//流程调用，流程为：连续free多次
		TEST_F(TestHbMemFreeBuf,hbmem_alloc_free_count){
			setup_alloc(1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
				EXPECT_EQ(hb_mem_free_buf(com_buf.fd), HB_MEM_ERR_INVALID_FD);
				EXPECT_EQ(hb_mem_free_buf(com_buf.fd), HB_MEM_ERR_INVALID_FD);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[m_j]), HB_MEM_ERR_INVALID_FD);
					EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[m_j]), HB_MEM_ERR_INVALID_FD);
				}
			}
			teardown_alloc(1, 0);
		}

		//流程调用，流程为：close后free
		TEST_F(TestHbMemFreeBuf,hbmem_close_free){
			setup_alloc(1,1);
			teardown_alloc(1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_free_buf(fd), HB_MEM_ERR_MODULE_NOT_FOUND);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_free_buf(fd), HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}
	}
}