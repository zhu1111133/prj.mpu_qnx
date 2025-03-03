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
		class TestHbMemDmaCopy: public :: testing::Test{
		protected:
			TestHbMemDmaCopy(){
			// You can do set-up work for each test here.
			}
			~TestHbMemDmaCopy(){
			// You can do clean-up work that doesn't throw exceptions here.
			}

			int32_t w = 1920, h = 1080; 
			int32_t format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			uint64_t size = 1024 * 4; 
			int32_t fd = 0;
			uint64_t offset = 0; 
			uint64_t offset_size = size;
			int32_t hbmem_num = 10;
			hb_mem_common_buf_t src_com_buf = {0, };
			hb_mem_graphic_buf_t src_graph_buf = {0, };
			hb_mem_common_buf_t dst_com_buf = {0, };
			hb_mem_graphic_buf_t dst_graph_buf = {0, };
			hb_mem_share_pool_t pool = {0, };

			void setup_alloc(uint32_t m_open, uint32_t m_alloc) {
				if (m_open == 1) {
					EXPECT_EQ(hb_mem_module_open(),0);
				}
				if (m_alloc == 1) {
					if ((strcmp(mHbmemBufFlag,"com") == 0) || (strcmp(mHbmemBufFlag,"share_pool") == 0)) {
						EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &src_com_buf), 0);
						EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &dst_com_buf), 0);
					} else if (strcmp(mHbmemBufFlag,"graph") == 0) {
						EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &src_graph_buf), 0);
						EXPECT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &dst_graph_buf), 0);
					} else if (strcmp(mHbmemBufFlag,"share_pool") == 0) {
						EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, flags, &pool), 0);
						EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &src_com_buf), 0);
						EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd, &dst_com_buf), 0);
					}
				}
			}

			void teardown_alloc(uint32_t m_close,uint32_t m_alloc_free){
				if (m_alloc_free == 1) {
					if ((strcmp(mHbmemBufFlag,"com") == 0) || (strcmp(mHbmemBufFlag,"share_pool") == 0)) {
						EXPECT_EQ(hb_mem_free_buf(src_com_buf.fd),0);
						EXPECT_EQ(hb_mem_free_buf(dst_com_buf.fd),0);
					} else if (strcmp(mHbmemBufFlag,"graph") == 0) {
						EXPECT_EQ(hb_mem_free_buf(src_graph_buf.fd[0]),0);
						EXPECT_EQ(hb_mem_free_buf(dst_graph_buf.fd[0]),0);
					} else if (strcmp(mHbmemBufFlag,"share_pool") == 0) {
						EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )src_com_buf.virt_addr),0);
						EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )dst_com_buf.virt_addr),0);
						EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
					}
				}
				if (m_close == 1) {
					EXPECT_EQ(hb_mem_module_close(), 0);
				}
			}
		};

		//parameter test
		//入参dst_vaddr正常测试，值为非NULL
		TEST_F(TestHbMemDmaCopy, normal){
			setup_alloc(1, 1);
			if((strcmp(mHbmemBufFlag,"com") == 0) || (strcmp(mHbmemBufFlag,"share_pool") == 0)) {
				EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_com_buf.virt_addr, (uint64_t)dst_com_buf.virt_addr, size), 0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int32_t m_j = 0; m_j < src_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_graph_buf.virt_addr[m_j],
							(uint64_t)dst_graph_buf.virt_addr[m_j], size), 0);
				}
			}
			teardown_alloc(1, 1);
		}

		//入参dst_vaddr异常测试，值为NULL
		TEST_F(TestHbMemDmaCopy, dst_vaddr_0){
			setup_alloc(1, 1);
			if((strcmp(mHbmemBufFlag,"com") == 0) || (strcmp(mHbmemBufFlag,"share_pool") == 0)) {
				EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_com_buf.virt_addr, 0ULL, size), HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int32_t m_j = 0; m_j < src_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_graph_buf.virt_addr[m_j], 0ULL, size),
							HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			teardown_alloc(1, 1);
		}

		//入参dst_vaddr异常测试，值为非法的vaddr
		TEST_F(TestHbMemDmaCopy, dst_vaddr_invalid){
			setup_alloc(1, 1);
			if((strcmp(mHbmemBufFlag,"com") == 0) || (strcmp(mHbmemBufFlag,"share_pool") == 0)) {
				EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_com_buf.virt_addr, 0xFFFFFFFFFFFFFFFF, size), HB_MEM_ERR_INVALID_VADDR);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int32_t m_j = 0; m_j < src_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_graph_buf.virt_addr[m_j], 0xFFFFFFFFFFFFFFFF, size),
							HB_MEM_ERR_INVALID_VADDR);
				}
			}
			teardown_alloc(1, 1);
		}

		//入参src_vaddr异常测试，值为NULL
		TEST_F(TestHbMemDmaCopy, _vaddr_0){
			setup_alloc(1, 1);
			if((strcmp(mHbmemBufFlag,"com") == 0) || (strcmp(mHbmemBufFlag,"share_pool") == 0)) {
				EXPECT_EQ(hb_mem_dma_copy(0ULL, (uint64_t)dst_com_buf.virt_addr, size), HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int32_t m_j = 0; m_j < src_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_dma_copy(0ULL, (uint64_t)dst_graph_buf.virt_addr[m_j], size),
							HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			teardown_alloc(1, 1);
		}

		//入参src_vaddr异常测试，值为非法的vaddr
		TEST_F(TestHbMemDmaCopy, src_vaddr_invalid){
			setup_alloc(1, 1);
			if((strcmp(mHbmemBufFlag,"com") == 0) || (strcmp(mHbmemBufFlag,"share_pool") == 0)) {
				EXPECT_EQ(hb_mem_dma_copy(0xFFFFFFFFFFFFFFFF, (uint64_t)dst_com_buf.virt_addr, size), HB_MEM_ERR_INVALID_VADDR);
			} else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int32_t m_j = 0; m_j < src_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_dma_copy(0xFFFFFFFFFFFFFFFF, (uint64_t)dst_graph_buf.virt_addr[m_j], size),
							HB_MEM_ERR_INVALID_VADDR);
				}
			}
			teardown_alloc(1, 1);
		}

		//入参size异常测试，值为0
		TEST_F(TestHbMemDmaCopy, size_0){
			setup_alloc(1, 1);
			if((strcmp(mHbmemBufFlag,"com") == 0) || (strcmp(mHbmemBufFlag,"share_pool") == 0)) {
				EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_com_buf.virt_addr, (uint64_t)dst_com_buf.virt_addr, 0), HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int32_t m_j = 0; m_j < src_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_graph_buf.virt_addr[m_j],
							(uint64_t)dst_graph_buf.virt_addr[m_j], 0), HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			teardown_alloc(1, 1);
		}

		//入参size异常测试，值为-1
		TEST_F(TestHbMemDmaCopy, size__1){
			setup_alloc(1, 1);
			if((strcmp(mHbmemBufFlag,"com") == 0) || (strcmp(mHbmemBufFlag,"share_pool") == 0)) {
				EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_com_buf.virt_addr, (uint64_t)dst_com_buf.virt_addr, -1), HB_MEM_ERR_INVALID_VADDR);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int32_t m_j = 0; m_j < src_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_graph_buf.virt_addr[m_j],
							(uint64_t)dst_graph_buf.virt_addr[m_j], -1), HB_MEM_ERR_INVALID_VADDR);
				}
			}
			teardown_alloc(1, 1);
		}

		//flow test
		//流程调用，流程为：不open，直接dma_copy
		TEST_F(TestHbMemDmaCopy, no_open){
			setup_alloc(0, 0);
			if((strcmp(mHbmemBufFlag,"com") == 0) || (strcmp(mHbmemBufFlag,"share_pool") == 0)) {
				EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_com_buf.virt_addr, (uint64_t)dst_com_buf.virt_addr, size),
						HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int32_t m_j = 0; m_j < src_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_graph_buf.virt_addr[m_j],
							(uint64_t)dst_graph_buf.virt_addr[m_j], size), HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			teardown_alloc(0, 0);
		}

		//流程调用，流程为：不alloc，直接dma_copy
		TEST_F(TestHbMemDmaCopy, no_alloc){
			setup_alloc(1, 0);
			if((strcmp(mHbmemBufFlag,"com") == 0) || (strcmp(mHbmemBufFlag,"share_pool") == 0)) {
				EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_com_buf.virt_addr, (uint64_t)dst_com_buf.virt_addr, size),
						HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int32_t m_j = 0; m_j < src_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_graph_buf.virt_addr[m_j],
							(uint64_t)dst_graph_buf.virt_addr[m_j], size), HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			teardown_alloc(1, 0);
		}

		//流程调用，流程为：多次dma_copy
		TEST_F(TestHbMemDmaCopy, multi_dma_cpy){
			setup_alloc(1, 1);
			if((strcmp(mHbmemBufFlag,"com") == 0) || (strcmp(mHbmemBufFlag,"share_pool") == 0)) {
				EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_com_buf.virt_addr, (uint64_t)dst_com_buf.virt_addr, size),
						0);
				EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_com_buf.virt_addr, (uint64_t)dst_com_buf.virt_addr, size),
						0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int32_t m_j = 0; m_j < src_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_graph_buf.virt_addr[m_j],
							(uint64_t)dst_graph_buf.virt_addr[m_j], size), 0);
					EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_graph_buf.virt_addr[m_j],
							(uint64_t)dst_graph_buf.virt_addr[m_j], size), 0);
				}
			}
			teardown_alloc(1, 1);
		}

		//流程调用，流程为：free之后dma_copy
		TEST_F(TestHbMemDmaCopy, after_free){
			setup_alloc(1, 1);
			teardown_alloc(0, 1);
			if((strcmp(mHbmemBufFlag,"com") == 0) || (strcmp(mHbmemBufFlag,"share_pool") == 0)) {
				EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_com_buf.virt_addr, (uint64_t)dst_com_buf.virt_addr, size),
						HB_MEM_ERR_INVALID_VADDR);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int32_t m_j = 0; m_j < src_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_graph_buf.virt_addr[m_j],
							(uint64_t)dst_graph_buf.virt_addr[m_j], size), HB_MEM_ERR_INVALID_VADDR);
				}
			}
			teardown_alloc(1, 0);
		}

		//流程调用，流程为：close之后dma_copy
		TEST_F(TestHbMemDmaCopy, after_close){
			setup_alloc(1, 1);
			teardown_alloc(1, 1);
			if((strcmp(mHbmemBufFlag,"com") == 0) || (strcmp(mHbmemBufFlag,"share_pool") == 0)) {
				EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_com_buf.virt_addr, (uint64_t)dst_com_buf.virt_addr, size),
						HB_MEM_ERR_MODULE_NOT_FOUND);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int32_t m_j = 0; m_j < src_graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_dma_copy((uint64_t)src_graph_buf.virt_addr[m_j],
							(uint64_t)dst_graph_buf.virt_addr[m_j], size), HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}

    }
}