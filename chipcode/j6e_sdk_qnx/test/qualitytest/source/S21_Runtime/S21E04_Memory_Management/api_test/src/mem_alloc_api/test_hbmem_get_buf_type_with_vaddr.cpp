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
    namespace get_buf_type_with_vaddr{
        class TestHbmemGetBufTypeWithVaddr: public :: testing::Test{
		protected:
			TestHbmemGetBufTypeWithVaddr(){
			}
			~TestHbmemGetBufTypeWithVaddr(){
			}

		public:
			uint64_t size = 1024 * 1024 * 10;
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			hb_mem_common_buf_t com_buf = {0, };
			int32_t width = 1920;
			int32_t height = 1080;
			int32_t format = MEM_PIX_FMT_YUV420P;
			int64_t stride = 0;
			int64_t vstride = 0;
			hb_mem_graphic_buf_t graph_buf = {0, };
			hb_mem_pool_t pool = {0, };
			hb_mem_buffer_type_t type = HB_MEM_BUFFER_TYPE_MAX;
			int32_t hbmem_num = 10;

			void setup_share(uint32_t m_open,uint32_t m_alloc){
				if (m_open == 1){
					EXPECT_EQ(hb_mem_module_open(),0);
				}
				if (m_alloc == 1){
					if(strcmp(mHbmemBufFlag,"com") == 0){
						EXPECT_EQ(hb_mem_alloc_com_buf(size,flags,&com_buf),0);
					}
					else if(strcmp(mHbmemBufFlag,"graph") == 0){
						EXPECT_EQ(hb_mem_alloc_graph_buf(width,height,format,flags,stride,vstride,&graph_buf),0);
					}
					else if(strcmp(mHbmemBufFlag,"pool") == 0){
						EXPECT_EQ(hb_mem_pool_create(size,flags,&pool),0);
						EXPECT_EQ(hb_mem_pool_alloc_buf(pool.fd,size,&com_buf),0);
					}
				}
			}

			void teardown_share(uint32_t m_close,uint32_t m_alloc_free){
				if (m_alloc_free == 1){
					if(strcmp(mHbmemBufFlag,"com") == 0){
						EXPECT_EQ(hb_mem_free_buf(com_buf.fd),0);
					}
					else if(strcmp(mHbmemBufFlag,"graph") == 0){
						EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]),0);
					}
					else if(strcmp(mHbmemBufFlag,"pool") == 0){
						EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)com_buf.virt_addr),0);
						EXPECT_EQ(hb_mem_pool_destroy(pool.fd),0);
					}
				}
				if (m_close == 1){
					EXPECT_EQ(hb_mem_module_close(), 0);
				}
			}
		};

		//parameters test
		//入参vaddr正常测试，值为vaddr
		TEST_F(TestHbmemGetBufTypeWithVaddr, normal_vaddr) {
			setup_share(1, 1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr, &type), 0);
			} else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[m_j], &type), 0);
				}
			} else if (strcmp(mHbmemBufFlag,"pool") == 0){
				EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr, &type), 0);
			}

			teardown_share(1, 1);
		}

		//入参vaddr正常测试，值为vaddr + offest
		TEST_F(TestHbmemGetBufTypeWithVaddr, normal_vaddr_offset) {
			setup_share(1, 1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr + 1, &type), 0);
			} else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[m_j] + 1, &type), 0);
				}
			} else if (strcmp(mHbmemBufFlag,"pool") == 0){
				EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr + 1, &type), 0);
			}

			teardown_share(1, 1);
		}

		//入参vaddr异常测试，值为非alloc分配的地址
		TEST_F(TestHbmemGetBufTypeWithVaddr, vaddr__1) {
			setup_share(1, 1);
			EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)-1, &type), HB_MEM_ERR_INVALID_VADDR);
			teardown_share(1, 1);
		}

		//入参vaddr异常测试，值为NULL
		TEST_F(TestHbmemGetBufTypeWithVaddr, vaddr_null) {
			setup_share(1, 1);
			EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)0, &type), HB_MEM_ERR_INVALID_PARAMS);
			teardown_share(1, 1);
		}

		//入参type正常测试，值为非NULL
		TEST_F(TestHbmemGetBufTypeWithVaddr, type_null) {
			setup_share(1, 1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr, NULL), HB_MEM_ERR_INVALID_PARAMS);
			} else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[m_j], NULL), HB_MEM_ERR_INVALID_PARAMS);
				}
			} else if (strcmp(mHbmemBufFlag,"pool") == 0){
				EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr, NULL), HB_MEM_ERR_INVALID_PARAMS);
			}
			teardown_share(1, 1);
		}
		//flow test

		//no open
		TEST_F(TestHbmemGetBufTypeWithVaddr,hbmem_noopen){
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr,&type),HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[m_j],&type),HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			if(strcmp(mHbmemBufFlag,"pool") == 0){
				EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr,&type),HB_MEM_ERR_INVALID_PARAMS);
			}
		}

		//all flow path loop call
		TEST_F(TestHbmemGetBufTypeWithVaddr,hbmem_loop_call){
			for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
				setup_share(1,1);
				if(strcmp(mHbmemBufFlag,"com") == 0){
					EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr,&type),0);
				}
				else if(strcmp(mHbmemBufFlag,"graph") == 0){
					for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
						EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[m_j],&type),0);
					}
				}
				else if(strcmp(mHbmemBufFlag,"pool") == 0){
					EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr,&type),0);
				}
				teardown_share(1,1);
			}
		}

		//free after get
		TEST_F(TestHbmemGetBufTypeWithVaddr,hbmem_free_after_get){
			setup_share(1,1);
			teardown_share(0,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr,&type),HB_MEM_ERR_INVALID_VADDR);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[m_j],&type),HB_MEM_ERR_INVALID_VADDR);
				}
			}
			else if(strcmp(mHbmemBufFlag,"pool") == 0){
				EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr,&type),HB_MEM_ERR_INVALID_VADDR);
			}
			teardown_share(1,0);
		}

		//alloc after continuous get
		TEST_F(TestHbmemGetBufTypeWithVaddr,hbmem_alloc_after_continuous_get){
			setup_share(1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr,&type),0);
				EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr,&type),0);
				EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr,&type),0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[m_j],&type),0);
					EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[m_j],&type),0);
					EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[m_j],&type),0);
				}
			}
			else if(strcmp(mHbmemBufFlag,"pool") == 0){
				EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr,&type),0);
				EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr,&type),0);
				EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr,&type),0);
			}
			teardown_share(1,1);
		}

		//流程调用，流程为：close后连续get
		TEST_F(TestHbmemGetBufTypeWithVaddr,hbmem_close_after_get){
			setup_share(1,1);
			teardown_share(1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr,&type),HB_MEM_ERR_MODULE_NOT_FOUND);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)graph_buf.virt_addr[m_j],&type),HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
			else if(strcmp(mHbmemBufFlag,"pool") == 0){
				EXPECT_EQ(hb_mem_get_buf_type_with_vaddr((uint64_t)com_buf.virt_addr,&type),HB_MEM_ERR_MODULE_NOT_FOUND);
			}
		}
	}
}
