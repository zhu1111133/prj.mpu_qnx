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
		class TestHbMemGetGraphBufWithVaddr: public :: testing::Test{
		protected:
			TestHbMemGetGraphBufWithVaddr(){
			// You can do set-up work for each test here.
			}
			~TestHbMemGetGraphBufWithVaddr(){
			// You can do clean-up work that doesn't throw exceptions here.
			}

			int32_t w = 1920, h = 1080; 
			int32_t format = MEM_PIX_FMT_NV12; 
			int32_t stride = 1920, vstride = 1080;
			int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
			hb_mem_graphic_buf_t graph_buf = {0, };
			hb_mem_graphic_buf_t get_graph_buf = {0, };
			uint64_t virt_addr = 1;
			uint64_t test_size = 0;
			int32_t planes = 0;
			size_t luma_size = 0, chroma_size = 0, total_size = 0;
			int32_t fd = 0;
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

			void setup_alloc(uint32_t m_open,uint32_t m_alloc) {
				if (m_open == 1){
					EXPECT_EQ(hb_mem_module_open(), 0);
				}
				if (m_alloc == 1){
					EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
				}
			}

			void teardown_alloc(uint32_t m_close,uint32_t m_free) {
				if (m_free == 1){
					EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
				}
				if (m_close == 1){
					EXPECT_EQ(hb_mem_module_close(), 0);
				}
			}
		};

		// Tests for hb_mem_get_graph_buf_with_vaddr_with_vaddr
		//graph_buf，入参addr正常测试，plane个vaddr都需要测试，值为alloc分配的地址,对比get和alloc出来的信息
		TEST_F(TestHbMemGetGraphBufWithVaddr, hbmem_get_graph_buf_with_vaddr_normal){
			printf("hbmem_get_graph_buf_with_vaddr_normal");
			hb_mem_graphic_buf_t info = {0, };
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			for (int j = 0; j < graph_buf.plane_cnt; j++) {
				EXPECT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)graph_buf.virt_addr[j], &info), 0);
				compare_get_graphic_buf(&graph_buf, &info, info.plane_cnt);
			}
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参addr异常测试，值为NULL
		TEST_F(TestHbMemGetGraphBufWithVaddr, hbmem_get_graph_buf_with_vaddr_virt_addr_0){
			printf("hbmem_get_graph_buf_with_vaddr_virt_addr_0");
			virt_addr = 0;
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			EXPECT_EQ(hb_mem_get_graph_buf_with_vaddr(virt_addr, &graph_buf), HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参buf异常测试，值为NULL
		TEST_F(TestHbMemGetGraphBufWithVaddr, hbmem_get_graph_buf_with_vaddr_buf_null){
			printf("hbmem_get_graph_buf_with_vaddr_buf_null");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			EXPECT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)graph_buf.virt_addr[0], NULL), HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参addr异常测试，值为非alloc分配的地址
		TEST_F(TestHbMemGetGraphBufWithVaddr, hbmem_get_graph_buf_with_vaddr_virt_addr_inval){
			printf("hbmem_get_graph_buf_with_vaddr_virt_addr_inval");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			EXPECT_EQ(hb_mem_get_graph_buf_with_vaddr(virt_addr, &graph_buf), HB_MEM_ERR_INVALID_VADDR);
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//graph_buf，入参addr正常测试，plane个vaddr都需要测试，值为vaddr + offest
		TEST_F(TestHbMemGetGraphBufWithVaddr, hbmem_get_graph_buf_with_vaddr_virt_addr_size_lt_length){
			printf("hbmem_get_graph_buf_with_vaddr_virt_addr_size_lt_length");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			for (int i = 0; i < graph_buf.plane_cnt; i++) {
				test_size = graph_buf.size[i] - 1;
				EXPECT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)graph_buf.virt_addr[i] + test_size, &graph_buf), 0);
			}
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//flow test
		//graph_buf，流程调用，流程为：不open,直接get
		TEST_F(TestHbMemGetGraphBufWithVaddr, hbmem_noopen_get) {
			EXPECT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)graph_buf.virt_addr, &get_graph_buf), HB_MEM_ERR_MODULE_NOT_FOUND);
		}

		//流程调用，流程为：不alloc,直接get
		TEST_F(TestHbMemGetGraphBufWithVaddr, hbmem_loop_get_mem) {
			for (int m_i = 0; m_i < hbmem_num; m_i++) {
				setup_alloc(1,1);
				for (int32_t m_i = 0; m_i < graph_buf.plane_cnt; m_i++){
					EXPECT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)graph_buf.virt_addr[m_i], &get_graph_buf), 0);
					compare_get_graphic_buf(&graph_buf,&get_graph_buf,graph_buf.plane_cnt);
				}
				teardown_alloc(1, 1);
			}
		}

		//
		TEST_F(TestHbMemGetGraphBufWithVaddr, hbmem_noalloc_get) {
			setup_alloc(1,0);
			EXPECT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)graph_buf.virt_addr, &get_graph_buf), HB_MEM_ERR_INVALID_VADDR);
			teardown_alloc(1, 0);
		}

		//流程调用，流程为：连续get多次，每次都对比get信息
		TEST_F(TestHbMemGetGraphBufWithVaddr, hbmem_get_count) {
			setup_alloc(1,1);
			for (int m_i = 0; m_i < 3; m_i++) {
				for (int m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)graph_buf.virt_addr[m_j], &get_graph_buf), 0);
					compare_get_graphic_buf(&graph_buf,&get_graph_buf,graph_buf.plane_cnt);
				}
			}
			teardown_alloc(1,1);
		}  

		//流程调用，流程为：free后get
		TEST_F(TestHbMemGetGraphBufWithVaddr, hbmem_free_get) {
			setup_alloc(1,1);
			teardown_alloc(0,1);
			EXPECT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)graph_buf.virt_addr, &get_graph_buf), HB_MEM_ERR_INVALID_VADDR);
			teardown_alloc(1,0);
		}

		//流程调用，流程为：close后get
		TEST_F(TestHbMemGetGraphBufWithVaddr, hbmem_close_get) {
			setup_alloc(1,1);
			teardown_alloc(1,1);
			EXPECT_EQ(hb_mem_get_graph_buf_with_vaddr((uint64_t)graph_buf.virt_addr, &get_graph_buf), HB_MEM_ERR_MODULE_NOT_FOUND);
		}
	}
}