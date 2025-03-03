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

static hb_mem_common_buf_t com_in_buf = {0, };
static hb_mem_common_buf_t com_out_buf = {0, };
static hb_mem_graphic_buf_t graph_in_buf = {0, };
static hb_mem_graphic_buf_t graph_out_buf = {0, };

namespace hb_mem_share_test{
	namespace wait_consume_status_with_vaddr{
		class TestHbmemWithConsumeStatusWithVaddr: public :: testing::Test{
		protected:
			TestHbmemWithConsumeStatusWithVaddr(){
			// You can do set-up work for each test here.
			}
			~TestHbmemWithConsumeStatusWithVaddr(){
			// You can do clean-up work that doesn't throw exceptions here.
			}

		public:
			uint64_t size = 1024 * 1024 * 1;
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			int32_t share_consume_cnt = 0;
			int32_t width = 1920;
			int32_t height = 1080;
			int32_t format = MEM_PIX_FMT_YUV420P;
			int64_t stride = 0;
			int64_t vstride = 0;
			hb_mem_share_pool_t pool = {0, };
			int64_t timeout = 0;
			int32_t hbmem_num = 10;
			int32_t share_client_cnt = 0;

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

		//parameter test
		//入参vaddr正常测试，值为import_buf的vaddr
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,import_normal){
			setup_share(1,1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )com_out_buf.virt_addr,share_client_cnt,timeout),0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )graph_out_buf.virt_addr[i],share_client_cnt,timeout),0);
				}
			}
			teardown_share(1,1,1);
		}

		//入参vaddr正常测试，值为import_buf的vaddr + offest
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,vaddr_offset){
			setup_share(1,1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )com_out_buf.virt_addr + 1000,share_client_cnt,timeout),0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )graph_out_buf.virt_addr[i] + 1000,share_client_cnt,timeout),0);
				}
			}
			teardown_share(1,1,1);
		}

		//入参vaddr正常测试，值为alloc_buf的vaddr
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,alloc_normal){
			setup_share(1,1,0);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )com_in_buf.virt_addr,share_client_cnt,timeout),0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )graph_in_buf.virt_addr[i],share_client_cnt,timeout),0);
				}
			}
			teardown_share(1,1,0);
		}

		//入参vaddr正常测试，值为alloc_buf的vaddr + offest
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,alloc_offset_normal){
			setup_share(1,1,0);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )com_in_buf.virt_addr + 1,share_client_cnt,timeout),0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )graph_in_buf.virt_addr[i] + 1,share_client_cnt,timeout),0);
				}
			}
			teardown_share(1,1,0);
		}

		//入参vaddr异常测试，值为NULL
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,vaddr_0){
			setup_share(1,1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr(0,share_client_cnt,timeout),HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr(0,share_client_cnt,timeout),HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			teardown_share(1,1,1);
		}

		//入参vaddr异常测试，值为有效vaddr -1
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,vaddr__1){
			setup_share(1,1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )com_out_buf.virt_addr - 1,share_client_cnt,timeout),HB_MEM_ERR_INVALID_VADDR);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )graph_out_buf.virt_addr[i] - 1,share_client_cnt,timeout),HB_MEM_ERR_INVALID_VADDR);
				}
			}
			teardown_share(1,1,1);
		}

		//
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,vaddr_size){
			setup_share(1,1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )com_out_buf.virt_addr + (com_out_buf.size * 2),share_client_cnt,timeout),HB_MEM_ERR_INVALID_VADDR);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )graph_out_buf.virt_addr[i] + graph_out_buf.size[i] ,share_client_cnt,timeout),HB_MEM_ERR_INVALID_VADDR);
				}
			}
			teardown_share(1,1,1);
		}

		//入参cnt正常测试，值为[0,)，共享客户端个数<=cnt
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,cnt_0){
			setup_share(1,1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )com_in_buf.virt_addr,0,timeout),0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )graph_in_buf.virt_addr[i],0,timeout),0);
				}
			}
			teardown_share(1,1,1);
		}

		//入参cnt正常测试，值为[0,)，共享客户端个数>cnt
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,cnt_over){
			setup_share(1,1,1);
			share_client_cnt = share_client_cnt + 5;
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )com_in_buf.virt_addr,share_client_cnt,timeout),0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )graph_in_buf.virt_addr[i],share_client_cnt,timeout),0);
				}
			}
			teardown_share(1,1,1);
		}

		//入参cnt异常测试，值为-1
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,cnt__1){
			setup_share(1,1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )com_in_buf.virt_addr,-1,timeout),HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )graph_in_buf.virt_addr[i],-1,timeout),HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			teardown_share(1,1,1);
		}

		static void *timeout__1(void *arg){
			int data_t = *(int *)arg;
			if (data_t == 0) {
				if(strcmp(mHbmemBufFlag,"com") == 0) {
					EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )com_in_buf.virt_addr,1,-1),0);
				}
				else if(strcmp(mHbmemBufFlag,"graph") == 0) {
					for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
						EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )graph_in_buf.virt_addr[i],1,-1),0);
					}
				}
			}
			else {
				sleep(1);
				if((strcmp(mHbmemBufFlag,"com") == 0) || (strcmp(mHbmemBufFlag,"share_pool") == 0)) {
					hb_mem_free_buf(com_out_buf.fd);
				}
				else if(strcmp(mHbmemBufFlag,"graph") == 0) {
					hb_mem_free_buf(graph_out_buf.fd[0]);
				}
			}

			return NULL;
		}

		//入参timeout测试，值为<0
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,timeout__1){
			setup_share(1,1,1);
			pthread_t loops_pthread[2];
			int data[2];
			for (int i = 0; i < 2; i++) {
				data[i] = i;
				pthread_create(&loops_pthread[i],NULL,timeout__1,(void *)&data[i]);
			}
			for (int i = 0; i < 2; i++){
				pthread_join(loops_pthread[i],NULL);
			}
			teardown_share(1,1,0);
		}

		//入参timeout测试，值为=0
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,timeout_0){
			setup_share(1,1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )com_in_buf.virt_addr,share_client_cnt,0),0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++){
					EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )graph_in_buf.virt_addr[i],share_client_cnt,0),0);
				}
			}
			teardown_share(1,1,1);
		}

		static void *timeout_g_1w_0(void *arg){
			int data_t = *(int *)arg;
			if (data_t == 0)
			{
				if(strcmp(mHbmemBufFlag,"com") == 0) {
					EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )com_in_buf.virt_addr,1,1000),0);
				}
				else if(strcmp(mHbmemBufFlag,"graph") == 0) {
					for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
						EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )graph_in_buf.virt_addr[i],1,1000),0);
					}
				}
			}
			else
			{
				if((strcmp(mHbmemBufFlag,"com") == 0) || (strcmp(mHbmemBufFlag,"share_pool") == 0)) {
					hb_mem_free_buf(com_out_buf.fd);
				}
				else if(strcmp(mHbmemBufFlag,"graph") == 0) {
					hb_mem_free_buf(graph_out_buf.fd[0]);
				}
			}

			return NULL;
		}

		//入参timeout测试，值为>0
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,timeout_g_1w_0){
			setup_share(1,1,1);
			pthread_t loops_pthread[2];
			int data[2];
			for (int i = 0; i < 2; i++) {
				data[i] = i;
				pthread_create(&loops_pthread[i],NULL,timeout_g_1w_0,(void *)&data[i]);
			}
			for (int i = 0; i < 2; i++){
				pthread_join(loops_pthread[i],NULL);
			}
			teardown_share(1,1,0);
		}

		//入参timeout测试，值为>0
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,timeout_g_1w_1){
			setup_share(1,1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )com_in_buf.virt_addr,0,1000),0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t )graph_in_buf.virt_addr[i],0,1000),0);
				}
			}
			teardown_share(1,1,1);
		}

		//flow test
		//all flow path loop call
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,hbmem_loop_call){
			for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
				setup_share(1,1,1);
				if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
					EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_in_buf.virt_addr,0,timeout),0);
				}
				if(strcmp(mHbmemBufFlag,"graph") == 0){
				    for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
				        EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_in_buf.virt_addr[0],0,timeout),0);
				    }
				}
				teardown_share(1,1,1);
			}
		}

		//no open
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,hbmem_noopen){
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_in_buf.virt_addr,0,timeout),HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_in_buf.virt_addr[m_j],0,timeout),HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}

		//no alloc
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,hbmem_noalloc){
			setup_share(1,0,0);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_in_buf.virt_addr,0,timeout),HB_MEM_ERR_INVALID_VADDR);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_in_buf.virt_addr[m_j],0,timeout),HB_MEM_ERR_INVALID_VADDR);
				}
			}
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//alloc after wait
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,hbmem_alloc_after_get){
			setup_share(1,1,0);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_in_buf.virt_addr,0,timeout),0);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_in_buf.virt_addr[m_j],0,timeout),0);
				}
			}
			teardown_share(1,1,0);
		}

		//import after wait
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,hbmem_import_after_wait){
			setup_share(1,1,1);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_in_buf.virt_addr,0,timeout),0);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_in_buf.virt_addr[m_j],0,timeout),0);
				}
			}
			teardown_share(1,1,1);
		}

		//inc after get
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,hbmem_inc_after_wait){
			setup_share(1,1,1);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&com_in_buf),0);
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_in_buf.virt_addr,1,timeout),0);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
			    EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_in_buf),0);
			    for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
			        EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_in_buf.virt_addr[m_j],1,timeout),0);
			    }
			}
			teardown_share(1,1,1);
		}

		//dec after get
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,hbmem_dec_after_wait){
			for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
				setup_share(1,1,1);
				if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
					EXPECT_EQ(hb_mem_inc_com_buf_consume_cnt(&com_in_buf),0);
					EXPECT_EQ(hb_mem_dec_consume_cnt(com_in_buf.fd),0);
					EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_in_buf.virt_addr,0,timeout),0);
				}
				if(strcmp(mHbmemBufFlag,"graph") == 0){
				    EXPECT_EQ(hb_mem_inc_graph_buf_consume_cnt(&graph_in_buf),0);
				    EXPECT_EQ(hb_mem_dec_consume_cnt(graph_in_buf.fd[0]),0);
				    for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
				        EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_in_buf.virt_addr[m_j],0,timeout),0);
				    }
				}
				teardown_share(1,1,1);
			}
		}

		//free in_buf after inc
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,hbmem_free_in_buf_after_wait){
			setup_share(1,1,1);
			teardown_share(0,1,0);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_out_buf.virt_addr,0,timeout),0);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_out_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_out_buf.virt_addr[m_j],0,timeout),0);
				}
			}
			teardown_share(1,0,1);
		}

		//free import_buf after inc
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,hbmem_free_import_buf_after_wait){
			setup_share(1,1,1);
			teardown_share(0,0,1);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_in_buf.virt_addr,0,timeout),0);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_in_buf.virt_addr[m_j],0,timeout),0);
				}
			}
			teardown_share(1,1,0);
		}

		//free all_buf after inc
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,hbmem_free_all_buf_after_wait){
			setup_share(1,1,1);
			teardown_share(0,1,1);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				if(strcmp(mHbmemBufFlag,"share_pool") == 0){
					EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
				}
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_in_buf.virt_addr,0,timeout),HB_MEM_ERR_INVALID_VADDR);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_in_buf.virt_addr[m_j],0,timeout),HB_MEM_ERR_INVALID_VADDR);
				}
			}
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//close after inc
		TEST_F(TestHbmemWithConsumeStatusWithVaddr,hbmem_close_after_wait){
			setup_share(1,1,1);
			teardown_share(1,1,1);
			if((strcmp(mHbmemBufFlag,"com") == 0) | (strcmp(mHbmemBufFlag,"share_pool") == 0)){
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)com_in_buf.virt_addr,0,timeout),HB_MEM_ERR_MODULE_NOT_FOUND);
			}
			if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
				EXPECT_EQ(hb_mem_wait_consume_status_with_vaddr((uint64_t)graph_in_buf.virt_addr[m_j],0,timeout),HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}
	}
}
