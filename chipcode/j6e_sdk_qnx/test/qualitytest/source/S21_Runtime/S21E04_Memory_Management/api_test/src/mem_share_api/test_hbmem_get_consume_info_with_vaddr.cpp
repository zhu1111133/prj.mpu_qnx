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

namespace hb_mem_share_test{
	namespace get_consume_info_with_vaddr{
		class TestHbmemGetConsumeInfoWithVaddr: public :: testing::Test{
		protected:
			TestHbmemGetConsumeInfoWithVaddr(){
			// You can do set-up work for each test here.
			}
			~TestHbmemGetConsumeInfoWithVaddr(){
			// You can do clean-up work that doesn't throw exceptions here.
			}

			uint64_t size = 1024 * 1024 * 1;
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			hb_mem_common_buf_t com_in_buf = {0, };
			hb_mem_common_buf_t com_out_buf = {0, };
			int32_t share_consume_cnt = 0;
			int32_t width = 1920;
			int32_t height = 1080;
			int32_t format = MEM_PIX_FMT_YUV420P;
			int64_t stride = 0;
			int64_t vstride = 0;
			hb_mem_graphic_buf_t graph_in_buf = {0, };
			hb_mem_graphic_buf_t graph_out_buf = {0, };
			hb_mem_share_pool_t pool = {0, };
			int32_t hbmem_num = 10;

			void setup_share(uint32_t m_open,uint32_t m_alloc,uint32_t m_import){
				if (m_open == 1){
					EXPECT_EQ(hb_mem_module_open(),0);
				}
				if (m_alloc == 1){
					if(strcmp(mHbmemBufFlag,"com") == 0){
						EXPECT_EQ(hb_mem_alloc_com_buf(size,flags,&com_in_buf),0);
					}
					if(strcmp(mHbmemBufFlag,"share_pool") == 0){
						EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
						EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd,&com_in_buf),0);
					}
					if(strcmp(mHbmemBufFlag,"graph") == 0){
						EXPECT_EQ(hb_mem_alloc_graph_buf(width,height,format,flags,stride,vstride,&graph_in_buf),0);
					}
				}
				if (m_import == 1){
					if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
						EXPECT_EQ(hb_mem_import_com_buf(&com_in_buf,&com_out_buf), 0);
					}
					if(strcmp(mHbmemBufFlag,"graph") == 0){
						EXPECT_EQ(hb_mem_import_graph_buf(&graph_in_buf,&graph_out_buf), 0);
					}
				}
			}

			void teardown_share(uint32_t m_close,uint32_t m_alloc_free,uint32_t m_import_free){
				if (m_alloc_free == 1){
					if(strcmp(mHbmemBufFlag,"com") == 0){
						EXPECT_EQ(hb_mem_free_buf(com_in_buf.fd),0);
					}
					if(strcmp(mHbmemBufFlag,"share_pool") == 0){
						EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )com_in_buf.virt_addr),0);
					}
					if(strcmp(mHbmemBufFlag,"graph") == 0){
						EXPECT_EQ(hb_mem_free_buf(graph_in_buf.fd[0]),0);
					}
				}
				if (m_import_free == 1){
					if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
						EXPECT_EQ(hb_mem_free_buf(com_out_buf.fd),0);
					}
					if(strcmp(mHbmemBufFlag,"graph") == 0){
						EXPECT_EQ(hb_mem_free_buf(graph_out_buf.fd[0]),0);
					}
				}
				if (m_close == 1){
					if(strcmp(mHbmemBufFlag,"share_pool") == 0){
						EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
					}
					EXPECT_EQ(hb_mem_module_close(), 0);
				}
			}
		};

		//parameters
		//入参vaddr正常测试，值为：alloc_buf的vaddr
		TEST_F(TestHbmemGetConsumeInfoWithVaddr,alloc_vaddr){
			setup_share(1,1,0);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_in_buf.virt_addr, &share_consume_cnt), 0);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_in_buf.virt_addr[m_j], &share_consume_cnt), 0);
				}
			}
			teardown_share(1,1,0);
		}

		//入参vaddr正常测试，值为：alloc_buf的vaddr + offest
		TEST_F(TestHbmemGetConsumeInfoWithVaddr,alloc_vaddr_offset){
			setup_share(1,1,0);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_in_buf.virt_addr + 1, &share_consume_cnt), 0);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_in_buf.virt_addr[m_j] + 1, &share_consume_cnt), 0);
				}
			}
			teardown_share(1,1,0);
		}

		//入参vaddr正常测试，值为：import_buf的vaddr
		TEST_F(TestHbmemGetConsumeInfoWithVaddr,import_vaddr){
			setup_share(1,1,1);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_out_buf.virt_addr, &share_consume_cnt), 0);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_out_buf.virt_addr[m_j], &share_consume_cnt), 0);
				}
			}
			teardown_share(1,1,1);
		}

		//入参vaddr正常测试，值为：import_buf的vaddr + offeset
		TEST_F(TestHbmemGetConsumeInfoWithVaddr,import_vaddr_offset){
			setup_share(1,1,1);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_out_buf.virt_addr + 1, &share_consume_cnt), 0);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_out_buf.virt_addr[m_j] + 1, &share_consume_cnt), 0);
				}
			}
			teardown_share(1,1,1);
		}

		//入参vaddr异常测试，值为：有效vaddr - 1
		TEST_F(TestHbmemGetConsumeInfoWithVaddr,vaddr__1){
			setup_share(1,1,1);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)-1, &share_consume_cnt), HB_MEM_ERR_INVALID_VADDR);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)-1, &share_consume_cnt), HB_MEM_ERR_INVALID_VADDR);
				}
			}
			teardown_share(1,1,1);
		}

		//入参vaddr异常测试，值为：NULL
		TEST_F(TestHbmemGetConsumeInfoWithVaddr,vaddr_null){
			setup_share(1,1,1);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)0, &share_consume_cnt), HB_MEM_ERR_INVALID_PARAMS);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)0, &share_consume_cnt), HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			teardown_share(1,1,1);
		}

		//入参cnt异常测试，值为：null
		TEST_F(TestHbmemGetConsumeInfoWithVaddr,cnt_null){
			setup_share(1,1,1);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_out_buf.virt_addr, NULL), HB_MEM_ERR_INVALID_PARAMS);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_out_buf.virt_addr[m_j], NULL), HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			teardown_share(1,1,1);
		}

		//flow test
		//no open
		TEST_F(TestHbmemGetConsumeInfoWithVaddr,hbmem_noopen){
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_in_buf.virt_addr,&share_consume_cnt),HB_MEM_ERR_INVALID_PARAMS);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_in_buf.virt_addr[m_j],&share_consume_cnt),HB_MEM_ERR_INVALID_PARAMS);
				}
			}
		}

		//no alloc
		TEST_F(TestHbmemGetConsumeInfoWithVaddr,hbmem_noalloc){
			setup_share(1,0,0);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_in_buf.virt_addr,&share_consume_cnt),HB_MEM_ERR_INVALID_PARAMS);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_in_buf.virt_addr[m_j],&share_consume_cnt),HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//all flow path loop call
		TEST_F(TestHbmemGetConsumeInfoWithVaddr,hbmem_loop_call){
			for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
				setup_share(1,1,1);
				if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
					EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&com_in_buf),0);
					EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_in_buf.virt_addr,&share_consume_cnt),0);
					EXPECT_EQ(share_consume_cnt,1);
					EXPECT_EQ(hb_mem_dec_consume_cnt(com_in_buf.fd),0);
				}
				if(strcmp(mHbmemBufFlag,"graph") == 0){
				    EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_in_buf),0);
				    for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
				        EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_in_buf.virt_addr[m_j],&share_consume_cnt),0);
				        EXPECT_EQ(share_consume_cnt,1);
				    }
				    EXPECT_EQ(hb_mem_dec_consume_cnt(graph_in_buf.fd[0]),0);
				}
				teardown_share(1,1,1);
			}
		}

		//alloc after get
		TEST_F(TestHbmemGetConsumeInfoWithVaddr,hbmem_alloc_after_get){
			setup_share(1,1,0);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_in_buf.virt_addr,&share_consume_cnt),0);
				EXPECT_EQ(share_consume_cnt,0);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_in_buf.virt_addr[m_j],&share_consume_cnt),0);
					EXPECT_EQ(share_consume_cnt,0);
				}
			}
			teardown_share(1,1,0);
		}

		//import after dec
		TEST_F(TestHbmemGetConsumeInfoWithVaddr,hbmem_import_after_get){
			setup_share(1,1,1);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_in_buf.virt_addr,&share_consume_cnt),0);
				EXPECT_EQ(share_consume_cnt,0);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_in_buf.virt_addr[m_j],&share_consume_cnt),0);
					EXPECT_EQ(share_consume_cnt,0);
				}
			}
			teardown_share(1,1,1);
		}

		//inc after get
		TEST_F(TestHbmemGetConsumeInfoWithVaddr,hbmem_inc_after_get){
			setup_share(1,1,1);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&com_in_buf),0);
				EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_in_buf.virt_addr,&share_consume_cnt),0);
				EXPECT_EQ(share_consume_cnt,1);
			}
			 if(strcmp(mHbmemBufFlag,"graph") == 0){
			    EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_in_buf),0);
			    for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
			        EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_in_buf.virt_addr[0],&share_consume_cnt),0);
			        EXPECT_EQ(share_consume_cnt,1);
			    }
			}
			teardown_share(1,1,1);
		}

		//dec after get
		TEST_F(TestHbmemGetConsumeInfoWithVaddr,hbmem_dec_after_get){
			for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
				setup_share(1,1,1);
				if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
					EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&com_in_buf),0);
					EXPECT_EQ(hb_mem_dec_consume_cnt(com_in_buf.fd),0);
					EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_in_buf.virt_addr,&share_consume_cnt),0);
					EXPECT_EQ(share_consume_cnt,0);
				}
				if(strcmp(mHbmemBufFlag,"graph") == 0){
				    EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_in_buf),0);
				    EXPECT_EQ(hb_mem_dec_consume_cnt(graph_in_buf.fd[0]),0);
				    for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
				        EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_in_buf.virt_addr[m_j],&share_consume_cnt),0);
				        EXPECT_EQ(share_consume_cnt,0);
				    }
				}
				teardown_share(1,1,1);
			}
		}

		//free in_buf after inc
		TEST_F(TestHbmemGetConsumeInfoWithVaddr,hbmem_free_in_buf_after_get){
			setup_share(1,1,1);
			teardown_share(0,1,0);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_out_buf.virt_addr,&share_consume_cnt),0);
				EXPECT_EQ(share_consume_cnt,0);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_out_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_out_buf.virt_addr[m_j],&share_consume_cnt),0);
					EXPECT_EQ(share_consume_cnt,0);
				}
			}
			teardown_share(1,0,1);
		}

		//free import_buf after inc
		TEST_F(TestHbmemGetConsumeInfoWithVaddr,hbmem_free_import_buf_after_get){
			setup_share(1,1,1);
			teardown_share(0,0,1);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_in_buf.virt_addr,&share_consume_cnt),0);
				EXPECT_EQ(share_consume_cnt,0);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_in_buf.virt_addr[m_j],&share_consume_cnt),0);
					EXPECT_EQ(share_consume_cnt,0);
				}
			}
			teardown_share(1,1,0);
		}

		//free all_buf after inc
		TEST_F(TestHbmemGetConsumeInfoWithVaddr,hbmem_free_all_buf_after_get){
			setup_share(1,1,1);
			teardown_share(0,1,1);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				if(strcmp(mHbmemBufFlag,"share_pool") == 0){
					EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
				}
				EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_in_buf.virt_addr,&share_consume_cnt),HB_MEM_ERR_INVALID_VADDR);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_in_buf.virt_addr[m_j],&share_consume_cnt),HB_MEM_ERR_INVALID_VADDR);
				}
			}
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//close after inc
		TEST_F(TestHbmemGetConsumeInfoWithVaddr,hbmem_close_after_get){
			setup_share(1,1,1);
			teardown_share(1,1,1);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)com_in_buf.virt_addr,&share_consume_cnt),HB_MEM_ERR_MODULE_NOT_FOUND);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_consume_info_with_vaddr((uint64_t)graph_in_buf.virt_addr[m_j],&share_consume_cnt),HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}
	}
}
