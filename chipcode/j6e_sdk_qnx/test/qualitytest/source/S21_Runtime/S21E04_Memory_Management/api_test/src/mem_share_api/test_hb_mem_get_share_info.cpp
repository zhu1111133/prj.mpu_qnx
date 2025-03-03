/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <gtest/gtest.h>
#include <hb_mem_mgr.h>
#include <hb_mem_err.h>
#include <getopt.h>
#include <stdint.h>
#include <iostream>
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/syscall.h>
#include <sys/types.h>
#include "../include/common.h"

namespace hb_mem_share_test{
        namespace test{

		class TestHbMemGetShareInfo: public :: testing::Test{
		protected:
			TestHbMemGetShareInfo(){
				// You can do set-up work for each test here.
			}
			~TestHbMemGetShareInfo(){
				// You can do clean-up work that doesn't throw exceptions here.
			}

			uint64_t size = 1024 * 1024 * 10; // 4k
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			hb_mem_common_buf_t com_in_buf = {0, };
			hb_mem_common_buf_t com_out_buf = {0, };
			int32_t client_cnt = 0;

			int32_t width = 1920;
			int32_t height = 1080;
			int32_t format = MEM_PIX_FMT_YUV420P;
			int64_t stride = 0;
			int64_t vstride = 0;
			hb_mem_graphic_buf_t graph_in_buf = {0, };
			hb_mem_graphic_buf_t graph_out_buf = {0, };
			int32_t hbmem_num = 10;

			void MyFreeAndClose(){
				if(strcmp(mHbmemBufFlag,"com") == 0) {
					hb_mem_free_buf(com_in_buf.fd);
				}
				else if(strcmp(mHbmemBufFlag,"graph") == 0) {
					hb_mem_free_buf(graph_in_buf.fd[0]);
				} else {
					printf("error buffer type: %s\n", mHbmemBufFlag);
				}
				hb_mem_module_close();
			}

			void flags_com_or_graph_buf(int import_flag )
			{
				if(strcmp(mHbmemBufFlag,"com") == 0) {
					hb_mem_alloc_com_buf(size,flags,&com_in_buf);
					if (import_flag == 1)
					{
						EXPECT_EQ(hb_mem_import_com_buf(&com_in_buf,&com_out_buf), 0);
					}
					
				}
				else if(strcmp(mHbmemBufFlag,"graph") == 0) {
					hb_mem_alloc_graph_buf(width,height,format,flags,stride,vstride,&graph_in_buf);
					if (import_flag == 1) {
						EXPECT_EQ(hb_mem_import_graph_buf(&graph_in_buf,&graph_out_buf), 0);
					}
				} else {
					printf("error buffer type: %s\n", mHbmemBufFlag);
				}
			}

			void setup_share(uint32_t m_open,uint32_t m_alloc,uint32_t m_import){
				if (m_open == 1){
					EXPECT_EQ(hb_mem_module_open(),0);
				}
				if (m_alloc == 1){
					if(strcmp(mHbmemBufFlag,"com") == 0){
						EXPECT_EQ(hb_mem_alloc_com_buf(size,flags,&com_in_buf),0);
					}
					else if(strcmp(mHbmemBufFlag,"graph") == 0){
						EXPECT_EQ(hb_mem_alloc_graph_buf(width,height,format,flags,stride,vstride,&graph_in_buf),0);
					} else {
						printf("error buffer type: %s\n", mHbmemBufFlag);
					}
				}
				if (m_import == 1){
					if(strcmp(mHbmemBufFlag,"com") == 0){
						EXPECT_EQ(hb_mem_import_com_buf(&com_in_buf,&com_out_buf), 0);
					}
					else if(strcmp(mHbmemBufFlag,"graph") == 0){
						EXPECT_EQ(hb_mem_import_graph_buf(&graph_in_buf,&graph_out_buf), 0);
					} else {
						printf("error buffer type: %s\n", mHbmemBufFlag);
					}
				}
			}

			void teardown_share(uint32_t m_close,uint32_t m_alloc_free,uint32_t m_import_free){
				if (m_alloc_free == 1){
					if(strcmp(mHbmemBufFlag,"com") == 0){
						EXPECT_EQ(hb_mem_free_buf(com_in_buf.fd),0);
					}
					else if(strcmp(mHbmemBufFlag,"graph") == 0){
						EXPECT_EQ(hb_mem_free_buf(graph_in_buf.fd[0]),0);
					} else {
						printf("error buffer type: %s\n", mHbmemBufFlag);
					}
				}
				if (m_import_free == 1){
					if(strcmp(mHbmemBufFlag,"com") == 0){
						EXPECT_EQ(hb_mem_free_buf(com_out_buf.fd),0);
					}
					else if(strcmp(mHbmemBufFlag,"graph") == 0){
						EXPECT_EQ(hb_mem_free_buf(graph_out_buf.fd[0]),0);
					} else {
						printf("error buffer type: %s\n", mHbmemBufFlag);
					}
				}
				if (m_close == 1){
					EXPECT_EQ(hb_mem_module_close(), 0);
				}
			}
		};

		//入参fd正常测试，值为已共享buf的fd
		TEST_F(TestHbMemGetShareInfo,import_normal){
			hb_mem_module_open();
			flags_com_or_graph_buf(1);
			if(strcmp(mHbmemBufFlag,"com") == 0)
			{
				EXPECT_EQ(hb_mem_get_share_info(com_out_buf.fd,&client_cnt),0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0)
			{
				for (int i = 0; i < graph_in_buf.plane_cnt; i++)
				{
					printf("graph_out_buf.fd[%d]\n",graph_out_buf.fd[i]);
					EXPECT_EQ(hb_mem_get_share_info(graph_out_buf.fd[i],&client_cnt),0);
				}
			}
			MyFreeAndClose();
		}

		//入参fd异常测试，值为未共享buf的fd
		TEST_F(TestHbMemGetShareInfo,no_import_normal){
			hb_mem_module_open();
			flags_com_or_graph_buf(0);
			if(strcmp(mHbmemBufFlag,"com") == 0)
			{
				EXPECT_EQ(hb_mem_get_share_info(com_in_buf.fd,&client_cnt),0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0)
			{
				for (int i = 0; i < graph_in_buf.plane_cnt; i++)
				{
				EXPECT_EQ(hb_mem_get_share_info(graph_in_buf.fd[i],&client_cnt),0);
				}
			}
			MyFreeAndClose();
		}

		//入参fd异常测试，值为-1
		TEST_F(TestHbMemGetShareInfo,fd__1){
			hb_mem_module_open();
			flags_com_or_graph_buf(1);
			if(strcmp(mHbmemBufFlag,"com") == 0)
			{
				EXPECT_EQ(hb_mem_get_share_info(-1,&client_cnt),HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0)
			{
				for (int i = 0; i < graph_in_buf.plane_cnt; i++)
				{
				EXPECT_EQ(hb_mem_get_share_info(-1,&client_cnt),HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			MyFreeAndClose();
		}

		//入参fd异常测试，值为无效fd，非负数且合理范围内
		TEST_F(TestHbMemGetShareInfo,fd_plus_100){
			hb_mem_module_open();
			flags_com_or_graph_buf(1);
			if(strcmp(mHbmemBufFlag,"com") == 0)
			{
				EXPECT_EQ(hb_mem_get_share_info(com_in_buf.fd + 100,&client_cnt),HB_MEM_ERR_INVALID_FD);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0)
			{
				for (int i = 0; i < graph_in_buf.plane_cnt; i++)
				{
				EXPECT_EQ(hb_mem_get_share_info(graph_in_buf.fd[i] + 100,&client_cnt),HB_MEM_ERR_INVALID_FD);
				}
			}
			MyFreeAndClose();
		}

		//入参share_client_cnt异常测试，值为NULL
		TEST_F(TestHbMemGetShareInfo,cnt_null){
			hb_mem_module_open();
			flags_com_or_graph_buf(1);
			if(strcmp(mHbmemBufFlag,"com") == 0)
			{
				EXPECT_EQ(hb_mem_get_share_info(com_in_buf.fd,NULL),HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0)
			{
				for (int i = 0; i < graph_in_buf.plane_cnt; i++)
				{
				EXPECT_EQ(hb_mem_get_share_info(graph_in_buf.fd[i],NULL),HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			MyFreeAndClose();
		}

		//flow test
		//all flow path loop call
		TEST_F(TestHbMemGetShareInfo,hbmem_loop_call){
			for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
				setup_share(1,1,1);
				if(strcmp(mHbmemBufFlag,"com") == 0){
					EXPECT_EQ(hb_mem_get_share_info(com_out_buf.fd,&client_cnt),0);
					EXPECT_EQ(client_cnt,2);
				}
				else if(strcmp(mHbmemBufFlag,"graph") == 0){
					for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
						EXPECT_EQ(hb_mem_get_share_info(graph_out_buf.fd[m_j],&client_cnt),0);
						EXPECT_EQ(client_cnt,2);
					}
				}
				teardown_share(1,1,1);
			}
		}

		//no open
		TEST_F(TestHbMemGetShareInfo,hbmem_noopen){
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_share_info(com_out_buf.fd,&client_cnt),HB_MEM_ERR_MODULE_NOT_FOUND);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				EXPECT_EQ(hb_mem_get_share_info(graph_out_buf.fd[0],&client_cnt),HB_MEM_ERR_MODULE_NOT_FOUND);
			}
		}

		//import before get share info
		TEST_F(TestHbMemGetShareInfo,hbmem_import_before_get){
			setup_share(1,1,0);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_share_info(com_in_buf.fd,&client_cnt),0);
				EXPECT_EQ(client_cnt,1);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_i = 0; m_i < graph_in_buf.plane_cnt; m_i++){
					EXPECT_EQ(hb_mem_get_share_info(graph_in_buf.fd[m_i],&client_cnt),0);
					EXPECT_EQ(client_cnt,1);
				}
			}
			teardown_share(1,1,0);
		}

		//free after get share info
		TEST_F(TestHbMemGetShareInfo,hbmem_free_after_get){
			setup_share(1,1,1);
			teardown_share(0,1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_share_info(com_out_buf.fd,&client_cnt),HB_MEM_ERR_INVALID_FD);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_i = 0; m_i < graph_in_buf.plane_cnt; m_i++){
					EXPECT_EQ(hb_mem_get_share_info(graph_out_buf.fd[m_i],&client_cnt),HB_MEM_ERR_INVALID_FD);
				}
			}
			teardown_share(1,0,0);
		}

		//continuous get share info
		TEST_F(TestHbMemGetShareInfo,hbmem_continuous_get){
			setup_share(1,1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_share_info(com_out_buf.fd,&client_cnt),0);
				EXPECT_EQ(client_cnt,2);
				EXPECT_EQ(hb_mem_get_share_info(com_out_buf.fd,&client_cnt),0);
				EXPECT_EQ(client_cnt,2);
				EXPECT_EQ(hb_mem_get_share_info(com_out_buf.fd,&client_cnt),0);
				EXPECT_EQ(client_cnt,2);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_i = 0; m_i < graph_in_buf.plane_cnt; m_i++){
					EXPECT_EQ(hb_mem_get_share_info(graph_out_buf.fd[m_i],&client_cnt),0);
					EXPECT_EQ(client_cnt,2);
					EXPECT_EQ(hb_mem_get_share_info(graph_out_buf.fd[m_i],&client_cnt),0);
					EXPECT_EQ(client_cnt,2);
					EXPECT_EQ(hb_mem_get_share_info(graph_out_buf.fd[m_i],&client_cnt),0);
					EXPECT_EQ(client_cnt,2);
				}
			}
			teardown_share(1,1,1);
		}

		//close after get share info
		TEST_F(TestHbMemGetShareInfo,hbmem_close_after_get){
			setup_share(1,1,1);
			teardown_share(1,1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_share_info(com_out_buf.fd,&client_cnt),HB_MEM_ERR_MODULE_NOT_FOUND);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_i = 0; m_i < graph_in_buf.plane_cnt; m_i++){
					EXPECT_EQ(hb_mem_get_share_info(graph_out_buf.fd[m_i],&client_cnt),HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}
    } //namespace
} //namespace
