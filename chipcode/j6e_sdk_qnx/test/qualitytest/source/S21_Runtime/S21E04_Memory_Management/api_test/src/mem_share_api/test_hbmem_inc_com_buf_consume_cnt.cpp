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
	namespace inc_com_buf_consume_cnt{
		class TestHbmemIncComBufConsumeCnt: public :: testing::Test{
		protected:
			TestHbmemIncComBufConsumeCnt(){
			// You can do set-up work for each test here.
			}
			~TestHbmemIncComBufConsumeCnt(){
			// You can do clean-up work that doesn't throw exceptions here.
			}

			uint64_t size = 1024 * 1024 * 1;
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			hb_mem_common_buf_t com_in_buf = {0, };
			hb_mem_common_buf_t com_out_buf = {0, };
			int32_t share_consume_cnt = 0;
			hb_mem_share_pool_t pool = {0, };
			int32_t hbmem_num = 10;

			void setup_share(uint32_t m_open,uint32_t m_alloc,uint32_t m_import){
				if (m_open == 1){
					EXPECT_EQ(hb_mem_module_open(),0);
				}
				if (m_alloc == 1){
					if(strcmp(mHbmemBufFlag,"share_pool") == 0){
						EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
						EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd,&com_in_buf),0);
					} else {
						EXPECT_EQ(hb_mem_alloc_com_buf(size,flags,&com_in_buf),0);
					}
				}
				if (m_import == 1){
					EXPECT_EQ(hb_mem_import_com_buf(&com_in_buf,&com_out_buf), 0);
				}
			}

			void teardown_share(uint32_t m_close,uint32_t m_alloc_free,uint32_t m_import_free){
				if (m_alloc_free == 1){
					if(strcmp(mHbmemBufFlag,"share_pool") == 0){
						EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )com_in_buf.virt_addr),0);
					} else {
						EXPECT_EQ(hb_mem_free_buf(com_in_buf.fd),0);
					}
				}
				if (m_import_free == 1){
					EXPECT_EQ(hb_mem_free_buf(com_out_buf.fd),0);
				}
				if (m_close == 1){
					if(strcmp(mHbmemBufFlag,"share_pool") == 0){
						EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
					}
					EXPECT_EQ(hb_mem_module_close(), 0);
				}
			}
		};

		//parameters test
		//入参buf正常测试，值为alloc_buf/import_buf
		TEST_F(TestHbmemIncComBufConsumeCnt,alloc_buf){
			setup_share(1,1,0);
			EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&com_in_buf), 0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(com_in_buf.fd),0);
			teardown_share(1,1,0);
		}

		//入参buf异常测试，值为非alloc_buf/import_buf
		TEST_F(TestHbmemIncComBufConsumeCnt,import_buf){
			setup_share(1,1,1);
			EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&com_out_buf), 0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(com_out_buf.fd),0);
			teardown_share(1,1,1);
		}

		//入参buf异常测试，值为NULL
		TEST_F(TestHbmemIncComBufConsumeCnt,buf_null){
			setup_share(1,1,0);
			EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(NULL), HB_MEM_ERR_INVALID_PARAMS);
			teardown_share(1,1,0);
		}

		//flow test
		//no open
		TEST_F(TestHbmemIncComBufConsumeCnt,hbmem_noopen){
			EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&com_in_buf),HB_MEM_ERR_INVALID_PARAMS);
		}

		//no alloc
		TEST_F(TestHbmemIncComBufConsumeCnt,hbmem_noalloc){
			setup_share(1,0,0);
			EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&com_in_buf),HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//all flow path loop call
		TEST_F(TestHbmemIncComBufConsumeCnt,hbmem_loop_call){
			for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
				setup_share(1,1,1);
				EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&com_in_buf),0);
				EXPECT_EQ(hb_mem_get_consume_info(com_in_buf.fd,&share_consume_cnt),0);
				EXPECT_EQ(share_consume_cnt,1);
				teardown_share(1,1,1);
			}
		}

		//alloc after inc
		TEST_F(TestHbmemIncComBufConsumeCnt,hbmem_alloc_after_inc){
			setup_share(1,1,0);
			EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&com_in_buf),0);
			teardown_share(1,1,0);
		}

		//import after inc
		TEST_F(TestHbmemIncComBufConsumeCnt,hbmem_import_after_inc){
			setup_share(1,1,1);
			EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&com_in_buf),0);
			teardown_share(1,1,1);
		}

		//dec after inc
		TEST_F(TestHbmemIncComBufConsumeCnt,hbmem_dec_after_inc){
			setup_share(1,1,1);
			EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&com_in_buf),0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(com_in_buf.fd),0);
			EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&com_in_buf),0);
			teardown_share(1,1,1);
		}

		//continuous inc
		TEST_F(TestHbmemIncComBufConsumeCnt,hbmem_continuous_inc){
			setup_share(1,1,1);
			EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&com_in_buf),0);
			EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&com_in_buf),0);
			EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&com_in_buf),0);
			teardown_share(1,1,1);
		}

		//free com_buf after inc
		TEST_F(TestHbmemIncComBufConsumeCnt,hbmem_free_com_buf_after_inc){
			setup_share(1,1,1);
			teardown_share(0,1,0);
			EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&com_out_buf),0);
			teardown_share(1,0,1);
		}

		//free com_buf after inc
		TEST_F(TestHbmemIncComBufConsumeCnt,hbmem_free_import_buf_after_inc){
			setup_share(1,1,1);
			teardown_share(0,0,1);
			EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&com_in_buf),0);
			teardown_share(1,1,0);
		}

		//free all_buf after inc
		TEST_F(TestHbmemIncComBufConsumeCnt,hbmem_free_all_buf_after_inc){
			setup_share(1,1,1);
			teardown_share(0,1,1);
			if(strcmp(mHbmemBufFlag,"share_pool") == 0){
				EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
			}
			EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&com_in_buf),HB_MEM_ERR_INVALID_FD);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//close after inc
		TEST_F(TestHbmemIncComBufConsumeCnt,hbmem_close_after_inc){
			setup_share(1,1,1);
			teardown_share(1,1,1);
			EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&com_in_buf),HB_MEM_ERR_MODULE_NOT_FOUND);
		}
	}
}
