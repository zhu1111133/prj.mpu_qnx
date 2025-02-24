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
	namespace inc_graph_buf_consume_cnt{
		class TestHbmemIncGraphBufConsumeCnt: public :: testing::Test{
		protected:
			TestHbmemIncGraphBufConsumeCnt(){
			// You can do set-up work for each test here.
			}
			~TestHbmemIncGraphBufConsumeCnt(){
			// You can do clean-up work that doesn't throw exceptions here.
			}

			int32_t share_consume_cnt = 0;
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			int32_t width = 1920;
			int32_t height = 1080;
			int32_t format = MEM_PIX_FMT_YUV420P;
			int64_t stride = 0;
			int64_t vstride = 0;
			hb_mem_graphic_buf_t graph_in_buf = {0, };
			hb_mem_graphic_buf_t graph_out_buf = {0, };
			int32_t hbmem_num = 10;

			void setup_share(uint32_t m_open,uint32_t m_alloc,uint32_t m_import){
				if (m_open == 1){
					EXPECT_EQ(hb_mem_module_open(),0);
				}
				if (m_alloc == 1){
					EXPECT_EQ(hb_mem_alloc_graph_buf(width,height,format,flags,stride,vstride,&graph_in_buf),0);
				}
				if (m_import == 1){
					EXPECT_EQ(hb_mem_import_graph_buf(&graph_in_buf,&graph_out_buf), 0);
				}
			}

			void teardown_share(uint32_t m_close,uint32_t m_alloc_free,uint32_t m_import_free){
				if (m_alloc_free == 1){
					EXPECT_EQ(hb_mem_free_buf(graph_in_buf.fd[0]),0);
				}
				if (m_import_free == 1){
					EXPECT_EQ(hb_mem_free_buf(graph_out_buf.fd[0]),0);
				}
				if (m_close == 1){
					EXPECT_EQ(hb_mem_module_close(), 0);
				}
			}
		};

		//parameters test
		//入参buf正常测试，值为alloc_buf/import_buf
		TEST_F(TestHbmemIncGraphBufConsumeCnt,alloc_buf){
			setup_share(1,1,0);
			EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_in_buf),0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(graph_in_buf.fd[0]),0);
			teardown_share(1,1,0);
		}

		//入参buf异常测试，值为非alloc_buf/import_buf
		TEST_F(TestHbmemIncGraphBufConsumeCnt,import_buf){
			setup_share(1,1,0);
			EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_out_buf),HB_MEM_ERR_INVALID_PARAMS);
			//EXPECT_EQ(hb_mem_dec_consume_cnt(graph_out_buf.fd[0]),0);
			teardown_share(1,1,0);
		}

		//入参buf异常测试，值为NULL
		TEST_F(TestHbmemIncGraphBufConsumeCnt,buf_null){
			setup_share(1,1,0);
			EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(NULL), HB_MEM_ERR_INVALID_PARAMS);
			teardown_share(1,1,0);
		}


		//flow test
		//all flow path loop call
		TEST_F(TestHbmemIncGraphBufConsumeCnt,hbmem_loop_call){
			for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
				setup_share(1,1,0);
				EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_in_buf),0);
				EXPECT_EQ(hb_mem_import_graph_buf(&graph_in_buf,&graph_out_buf), 0);
				EXPECT_EQ(hb_mem_get_consume_info(graph_in_buf.fd[0],&share_consume_cnt),0);
				EXPECT_EQ(share_consume_cnt,1);
				teardown_share(1,1,1);
			}
		}

		//no open
		TEST_F(TestHbmemIncGraphBufConsumeCnt,hbmem_noopen){
			EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_in_buf), HB_MEM_ERR_INVALID_PARAMS);
		}

		//no alloc
		TEST_F(TestHbmemIncGraphBufConsumeCnt,hbmem_noalloc){
			setup_share(1,0,0);
			EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_in_buf), HB_MEM_ERR_INVALID_PARAMS);
			teardown_share(1,0,0);
		}

		//alloc after inc
		TEST_F(TestHbmemIncGraphBufConsumeCnt,hbmem_alloc_after_inc){
			setup_share(1,1,0);
			EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_in_buf),0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(graph_in_buf.fd[0]),0);
			teardown_share(1,1,0);
		}

		//import after inc
		TEST_F(TestHbmemIncGraphBufConsumeCnt,hbmem_import_after_inc){
			setup_share(1,1,1);
			EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_in_buf),0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(graph_in_buf.fd[0]),0);
			teardown_share(1,1,1);
		}

		//dec after inc
		TEST_F(TestHbmemIncGraphBufConsumeCnt,hbmem_dec_after_inc){
			setup_share(1,1,1);
			EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_in_buf),0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(graph_in_buf.fd[0]),0);
			EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_in_buf),0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(graph_in_buf.fd[0]),0);
			teardown_share(1,1,1);
		}

		//continuous inc
		TEST_F(TestHbmemIncGraphBufConsumeCnt,hbmem_continuous_inc){
			setup_share(1,1,1);
			EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_in_buf),0);
			EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_in_buf),0);
			EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_in_buf),0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(graph_in_buf.fd[0]),0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(graph_in_buf.fd[0]),0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(graph_in_buf.fd[0]),0);
			teardown_share(1,1,1);
		}

		//free com_buf after inc
		TEST_F(TestHbmemIncGraphBufConsumeCnt,hbmem_free_graph_buf_after_inc){
			setup_share(1,1,1);
			teardown_share(0,1,0);
			EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_out_buf),0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(graph_out_buf.fd[0]),0);
			teardown_share(1,0,1);
		}

		//free com_buf after inc
		TEST_F(TestHbmemIncGraphBufConsumeCnt,hbmem_free_import_buf_after_inc){
			setup_share(1,1,1);
			teardown_share(0,0,1);
			EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_in_buf),0);
			EXPECT_EQ(hb_mem_dec_consume_cnt(graph_in_buf.fd[0]),0);
			teardown_share(1,1,0);
		}

		//free all_buf after inc
		TEST_F(TestHbmemIncGraphBufConsumeCnt,hbmem_free_all_buf_after_inc){
			setup_share(1,1,1);
			teardown_share(0,1,1);
			EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_in_buf),HB_MEM_ERR_INVALID_FD);
			teardown_share(1,0,0);
		}

		//close after inc
		TEST_F(TestHbmemIncGraphBufConsumeCnt,hbmem_close_after_inc){
			setup_share(1,1,1);
			teardown_share(1,1,1);
			EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_in_buf),HB_MEM_ERR_MODULE_NOT_FOUND);
		}
	}
}
