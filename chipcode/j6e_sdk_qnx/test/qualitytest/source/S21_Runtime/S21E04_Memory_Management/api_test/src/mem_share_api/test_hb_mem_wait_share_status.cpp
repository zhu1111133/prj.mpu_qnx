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

static hb_mem_common_buf_t com_in_buf = {0, };
static hb_mem_common_buf_t com_out_buf = {0, };
static hb_mem_graphic_buf_t graph_in_buf = {0, };
static hb_mem_graphic_buf_t graph_out_buf = {0, };

namespace hb_mem_share_test{
        namespace test{

		class TestHbMemWaitShareStatus: public :: testing::Test{
		protected:
			TestHbMemWaitShareStatus(){
				// You can do set-up work for each test here.
			}
			~TestHbMemWaitShareStatus(){
				// You can do clean-up work that doesn't throw exceptions here.
			}
		
		public:

			uint64_t size = 1024 * 1024 * 10; // 4k
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;

			int32_t width = 1920;
			int32_t height = 1080;
			int32_t format = MEM_PIX_FMT_YUV420P;
			int64_t stride = 0;
			int64_t vstride = 0;

			int32_t share_client_cnt = 10;
			int32_t timeout = 0;
			int flag_cnt_0 = 0;
			int32_t hbmem_num = 10;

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
					}
				}
				if (m_import == 1){
					if(strcmp(mHbmemBufFlag,"com") == 0){
						EXPECT_EQ(hb_mem_import_com_buf(&com_in_buf,&com_out_buf), 0);
					}
					else if(strcmp(mHbmemBufFlag,"graph") == 0){
						EXPECT_EQ(hb_mem_import_graph_buf(&graph_in_buf,&graph_out_buf), 0);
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
					}
				}
				if (m_import_free == 1){
					if(strcmp(mHbmemBufFlag,"com") == 0){
						EXPECT_EQ(hb_mem_free_buf(com_out_buf.fd),0);
					}
					else if(strcmp(mHbmemBufFlag,"graph") == 0){
						EXPECT_EQ(hb_mem_free_buf(graph_out_buf.fd[0]),0);
					}
				}
				if (m_close == 1){
					EXPECT_EQ(hb_mem_module_close(), 0);
				}
			}
		};

		//
		TEST_F(TestHbMemWaitShareStatus,import_normal){
			setup_share(1, 1, 1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_wait_share_status(com_out_buf.fd,share_client_cnt,timeout),0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_wait_share_status(graph_out_buf.fd[i],share_client_cnt,timeout),0);
				}
			}
			teardown_share(1, 1, 1);
		}

		//
		TEST_F(TestHbMemWaitShareStatus,alloc_normal){
			setup_share(1, 1, 0);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_wait_share_status(com_in_buf.fd,share_client_cnt,timeout),0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_wait_share_status(graph_in_buf.fd[i],share_client_cnt,timeout),0);
				}
			}
			teardown_share(1, 1, 0);
		}

		//
		TEST_F(TestHbMemWaitShareStatus,fd__1){
			setup_share(1, 1, 1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_wait_share_status(-1,share_client_cnt,timeout),HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_wait_share_status(-1,share_client_cnt,timeout),HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			teardown_share(1, 1, 1);
		}

		//
		TEST_F(TestHbMemWaitShareStatus,fd_plus_100){
			setup_share(1, 1, 1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_wait_share_status(com_out_buf.fd + 100,share_client_cnt,timeout),HB_MEM_ERR_INVALID_FD);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_wait_share_status(graph_out_buf.fd[i] + 100,share_client_cnt,timeout),HB_MEM_ERR_INVALID_FD);
				}
			}
			teardown_share(1, 1, 1);
		}

		//
		TEST_F(TestHbMemWaitShareStatus,cnt_0){
			setup_share(1, 1, 1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_wait_share_status(com_in_buf.fd,0,timeout),HB_MEM_ERR_WAIT_SHARE_FAILURE);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_wait_share_status(graph_in_buf.fd[i],0,timeout),HB_MEM_ERR_WAIT_SHARE_FAILURE);
				}
			}
			teardown_share(1, 1, 1);
		}

		//
		TEST_F(TestHbMemWaitShareStatus,cnt_normal){
			setup_share(1, 1, 1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_wait_share_status(com_in_buf.fd,share_client_cnt,timeout),0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_wait_share_status(graph_in_buf.fd[i],share_client_cnt,timeout),0);
				}
			}
			teardown_share(1, 1, 1);
		}

		//
		TEST_F(TestHbMemWaitShareStatus,cnt__1){
			setup_share(1, 1, 1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_wait_share_status(com_in_buf.fd,-1,timeout),HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_wait_share_status(graph_in_buf.fd[i],-1,timeout),HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			teardown_share(1, 1, 1);
		}

		void *timeout__1(void *arg){
			int data_t = *(int *)arg;
			if (data_t == 0) {
				if(strcmp(mHbmemBufFlag,"com") == 0) {
					EXPECT_EQ(hb_mem_wait_share_status(com_in_buf.fd, 1, -1),0);
				} else if(strcmp(mHbmemBufFlag,"graph") == 0) {
					for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
						EXPECT_EQ(hb_mem_wait_share_status(graph_in_buf.fd[i],1,-1),0);
					}
				}
			}
			else {
				sleep(1);
				if(strcmp(mHbmemBufFlag,"com") == 0) {
					hb_mem_free_buf(com_out_buf.fd);
				}
				else if(strcmp(mHbmemBufFlag,"graph") == 0) {
					hb_mem_free_buf(graph_out_buf.fd[0]);
				}
			}

			return NULL;
		}

		//
		TEST_F(TestHbMemWaitShareStatus,timeout__1){
			setup_share(1, 1, 1);
			pthread_t loops_pthread[2];
			int data[2];

			for (int i = 0; i < 2; i++) {
				data[i] = i;
				pthread_create(&loops_pthread[i],NULL,timeout__1,(void *)&data[i]);
			}
			for (int i = 0; i < 2; i++){
				pthread_join(loops_pthread[i],NULL);
			}
			teardown_share(1, 1, 0);
		}

		void *timeout_0(void *arg){
			int data_t = *(int *)arg;
			int32_t ret = 0;
			if (data_t == 0) {
				if(strcmp(mHbmemBufFlag,"com") == 0) {
					ret = hb_mem_wait_share_status(com_in_buf.fd, 1, 0);
					if (ret == HB_MEM_ERR_WAIT_SHARE_FAILURE)
						return NULL;
					EXPECT_EQ(ret, 0);
				}
				else if(strcmp(mHbmemBufFlag,"graph") == 0) {
					for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
						ret = hb_mem_wait_share_status(graph_in_buf.fd[i],1,0);
						if (ret == HB_MEM_ERR_WAIT_SHARE_FAILURE)
							return NULL;
						EXPECT_EQ(ret, 0);
					}
				}
			}
			else {
				sleep(1);
				if(strcmp(mHbmemBufFlag,"com") == 0) {
					hb_mem_free_buf(com_out_buf.fd);
				}
				else if(strcmp(mHbmemBufFlag,"graph") == 0) {
					hb_mem_free_buf(graph_out_buf.fd[0]);
				}
			}

			return NULL;
		}

		//
		TEST_F(TestHbMemWaitShareStatus,timeout_0){
			pthread_t loops_pthread[2];
			int data[2];

			setup_share(1, 1, 1);
			for (int i = 0; i < 2; i++) {
				data[i] = i;
				pthread_create(&loops_pthread[i],NULL,timeout_0,(void *)&data[i]);
			}
			for (int i = 0; i < 2; i++){
				pthread_join(loops_pthread[i],NULL);
			}
			teardown_share(1, 1, 0);
		}

		void *timeout_g_1w_0(void *arg){
			int date_t = *(int *)arg;
			if (date_t == 0) {
				if(strcmp(mHbmemBufFlag,"com") == 0) {
					EXPECT_EQ(hb_mem_wait_share_status(com_in_buf.fd,1,1000),0);
				}
				else if(strcmp(mHbmemBufFlag,"graph") == 0) {
					for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
						EXPECT_EQ(hb_mem_wait_share_status(graph_in_buf.fd[i],1,1000),0);
					}
				}
			}
			else {
				if(strcmp(mHbmemBufFlag,"com") == 0) {
					// hb_mem_free_buf(com_out_buf.fd);
					//printf("com_in_buf.virt_addr = %lx, com_out_buf.virt_addr = %lx \n",(uint64_t)com_in_buf.virt_addr, (uint64_t)com_out_buf.virt_addr);
					hb_mem_free_buf_with_vaddr((uint64_t)com_out_buf.virt_addr);
				} else if(strcmp(mHbmemBufFlag,"graph") == 0) {
					hb_mem_free_buf(graph_out_buf.fd[0]);
				}
			}

			return NULL;
		}

		//
		TEST_F(TestHbMemWaitShareStatus,timeout_g_1w_0){
			pthread_t loops_pthread[2];
			int data[2];

			setup_share(1, 1, 1);
			for (int i = 0; i < 2; i++) {
				data[i] = i;
				pthread_create(&loops_pthread[i],NULL,timeout_g_1w_0,(void *)&data[i]);
			}
			for (int i = 0; i < 2; i++){
				pthread_join(loops_pthread[i],NULL);
			}
			teardown_share(1, 1, 0);
		}

		//
		TEST_F(TestHbMemWaitShareStatus,timeout_g_1w_1){
			setup_share(1, 1, 1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_wait_share_status(com_in_buf.fd,0,1000),HB_MEM_ERR_TIMEOUT);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_wait_share_status(graph_in_buf.fd[i],0,1000),HB_MEM_ERR_TIMEOUT);
				}
			}
			teardown_share(1, 1, 1);
		}

		//flow test
		void *cnt_eq_0_thread(void *arg){
			int m_data_i = *(int *)arg;
			int32_t ret = 0;
			if (m_data_i == 0){
				if(strcmp(mHbmemBufFlag,"com") == 0){
					ret = hb_mem_wait_share_status(com_in_buf.fd,0,-1);
				}
				else if(strcmp(mHbmemBufFlag,"graph") == 0){
					ret = hb_mem_wait_share_status(graph_in_buf.fd[0],0,-1);
				}
				if (ret == 0)
					return NULL;
				EXPECT_EQ(ret, HB_MEM_ERR_INVALID_FD);
			}
			else{
				if(strcmp(mHbmemBufFlag,"com") == 0){
					EXPECT_EQ(hb_mem_free_buf(com_in_buf.fd),0);
					EXPECT_EQ(hb_mem_free_buf(com_out_buf.fd),0);
				}
				else if(strcmp(mHbmemBufFlag,"graph") == 0){
					EXPECT_EQ(hb_mem_free_buf(graph_in_buf.fd[0]),0);
					EXPECT_EQ(hb_mem_free_buf(graph_out_buf.fd[0]),0);
				}
			}    

			return NULL;            
		}

		//all flow path loop call
		TEST_F(TestHbMemWaitShareStatus,hbmem_loop_call){
			for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
				setup_share(1,1,1);
				if(strcmp(mHbmemBufFlag,"com") == 0){
					EXPECT_EQ(hb_mem_wait_share_status(com_in_buf.fd,share_client_cnt,timeout),0);
				}
				else if(strcmp(mHbmemBufFlag,"graph") == 0){
					for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_wait_share_status(graph_in_buf.fd[m_j],share_client_cnt,timeout),0);
					}
				}
				teardown_share(1,1,1);
			}
		}

		//no open
		TEST_F(TestHbMemWaitShareStatus,hbmem_noopen){
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_wait_share_status(com_in_buf.fd,share_client_cnt,timeout),HB_MEM_ERR_MODULE_NOT_FOUND);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_wait_share_status(graph_in_buf.fd[m_j],share_client_cnt,timeout),HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}

		//import before wait
		TEST_F(TestHbMemWaitShareStatus,hbmem_import_before_wait){
			setup_share(1,1,0);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_wait_share_status(com_in_buf.fd,share_client_cnt,timeout),0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_wait_share_status(graph_in_buf.fd[m_j],share_client_cnt,timeout),0);
				}
			}
			teardown_share(1,1,0);
		}

		//free after wait
		TEST_F(TestHbMemWaitShareStatus,hbmem_free_after_wait){
			setup_share(1,1,0);
			teardown_share(0,1,0);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_wait_share_status(com_in_buf.fd,share_client_cnt,timeout),HB_MEM_ERR_INVALID_FD);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_wait_share_status(graph_in_buf.fd[m_j],share_client_cnt,timeout),HB_MEM_ERR_INVALID_FD);
				}
			}
			teardown_share(1,0,0);
		}

		//continuous wait   
		TEST_F(TestHbMemWaitShareStatus,hbmem_continuous_wait){
			setup_share(1,1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_wait_share_status(com_in_buf.fd,share_client_cnt,timeout),0);
				EXPECT_EQ(hb_mem_wait_share_status(com_in_buf.fd,share_client_cnt,timeout),0);
				EXPECT_EQ(hb_mem_wait_share_status(com_in_buf.fd,share_client_cnt,timeout),0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_wait_share_status(graph_in_buf.fd[m_j],share_client_cnt,timeout),0);
					EXPECT_EQ(hb_mem_wait_share_status(graph_in_buf.fd[m_j],share_client_cnt,timeout),0);
					EXPECT_EQ(hb_mem_wait_share_status(graph_in_buf.fd[m_j],share_client_cnt,timeout),0);
				}
			}
			teardown_share(1,1,1);
		}

		//verify cnt eq 0
		TEST_F(TestHbMemWaitShareStatus,hbmem_cnt_eq_0){
			setup_share(1,1,1);
			pthread_t m_loops_pthread[2];
			int32_t m_data[2];
			for (int32_t m_i = 0; m_i < 2; m_i++){
				m_data[m_i] = m_i;
				pthread_create(&m_loops_pthread[m_i],NULL,cnt_eq_0_thread,(void *)&m_data[m_i]);
			}
			for (int32_t m_i = 0; m_i < 2; m_i++){
				pthread_join(m_loops_pthread[m_i],NULL);
			}
			teardown_share(1,0,0);
		}

		//close after wait
		TEST_F(TestHbMemWaitShareStatus,hbmem_close_after_wait){
			setup_share(1,1,0);
			teardown_share(1,1,0);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_wait_share_status(com_in_buf.fd,share_client_cnt,timeout),HB_MEM_ERR_MODULE_NOT_FOUND);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_wait_share_status(graph_in_buf.fd[m_j],share_client_cnt,timeout),HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}
	} //namespace
} //namespace
