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

		class TestHbMemGetShareInfoWithVaddr: public :: testing::Test{
		protected:
			TestHbMemGetShareInfoWithVaddr(){
				// You can do set-up work for each test here.
			}
			~TestHbMemGetShareInfoWithVaddr(){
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
				}
				hb_mem_module_close();
			}

			void flags_com_or_graph_buf(int import_flag )
			{
				if(strcmp(mHbmemBufFlag,"com") == 0) {
					hb_mem_alloc_com_buf(size,flags,&com_in_buf);
					if (import_flag == 1) {
						EXPECT_EQ(hb_mem_import_com_buf(&com_in_buf, &com_out_buf), 0);
					}
					
				}
				else if(strcmp(mHbmemBufFlag,"graph") == 0) {
					hb_mem_alloc_graph_buf(width, height, format, flags, stride, vstride, &graph_in_buf);
					if (import_flag == 1) {
						EXPECT_EQ(hb_mem_import_graph_buf(&graph_in_buf, &graph_out_buf), 0);
					}
				}
			}

			void setup_share(uint32_t m_open,uint32_t m_alloc,uint32_t m_import){
				if (m_open == 1){
					EXPECT_EQ(hb_mem_module_open(),0);
				}
				if (m_alloc == 1){
					if(strcmp(mHbmemBufFlag,"com") == 0){
						EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_in_buf),0);
					}
					else if(strcmp(mHbmemBufFlag,"graph") == 0){
						EXPECT_EQ(hb_mem_alloc_graph_buf(width, height, format, flags, stride, vstride, &graph_in_buf),0);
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

		//入参vaddr正常测试，值为已共享buf的vaddr
		TEST_F(TestHbMemGetShareInfoWithVaddr,normal){
			hb_mem_module_open();
			flags_com_or_graph_buf(1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_in_buf.virt_addr,&client_cnt),0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)graph_in_buf.virt_addr[i],&client_cnt),0);
				}
			}
			MyFreeAndClose();
		}

		//入参fd正常测试，值为已共享buf的vaddr + offset
		TEST_F(TestHbMemGetShareInfoWithVaddr,vaddr_offset){
			hb_mem_module_open();
			flags_com_or_graph_buf(1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_out_buf.virt_addr + 100,&client_cnt),0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)graph_out_buf.virt_addr[i] + 100,&client_cnt),0);
				}
			}
			MyFreeAndClose();
		}

		//入参vaddr异常测试，值为NULL
		TEST_F(TestHbMemGetShareInfoWithVaddr,vaddr_0){
			hb_mem_module_open();
			flags_com_or_graph_buf(1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_get_share_info_with_vaddr(0,&client_cnt),HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_get_share_info_with_vaddr(0,&client_cnt),HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			MyFreeAndClose();
		}

		//入参vaddr异常测试，值为无效vaddr，未共享buf的vaddr,vaddr-1或vaddr+size
		TEST_F(TestHbMemGetShareInfoWithVaddr,vaddr__1){
			hb_mem_module_open();
			flags_com_or_graph_buf(1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_out_buf.virt_addr - 1,&client_cnt),HB_MEM_ERR_INVALID_VADDR);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)graph_out_buf.virt_addr[i] - 1,&client_cnt),HB_MEM_ERR_INVALID_VADDR);
				}
			}
			MyFreeAndClose();
		}

		//入参vaddr异常测试，值为无效vaddr，未共享buf的vaddr,vaddr-1或vaddr+size
		TEST_F(TestHbMemGetShareInfoWithVaddr,vaddr_size){
			hb_mem_module_open();
			flags_com_or_graph_buf(1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_out_buf.virt_addr + (com_out_buf.size * 2),&client_cnt),HB_MEM_ERR_INVALID_VADDR);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)graph_out_buf.virt_addr[i] + graph_out_buf.size[i],&client_cnt),HB_MEM_ERR_INVALID_VADDR);
				}
			}
			MyFreeAndClose();
		}

		//入参share_client_cnt异常测试，值为NULL
		TEST_F(TestHbMemGetShareInfoWithVaddr,client_null){
			hb_mem_module_open();
			flags_com_or_graph_buf(1);
			if(strcmp(mHbmemBufFlag,"com") == 0) {
				EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_out_buf.virt_addr,NULL),HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0) {
				for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
					EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)graph_out_buf.virt_addr[i],NULL),HB_MEM_ERR_INVALID_PARAMS);
				}
			}
			MyFreeAndClose();
		}

		//flow test
		//no open
		TEST_F(TestHbMemGetShareInfoWithVaddr,hbmem_noopen){
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_in_buf.virt_addr,&client_cnt),HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)graph_in_buf.virt_addr[0],&client_cnt),HB_MEM_ERR_INVALID_PARAMS);
			}
		}

		//all flow path loop call
		TEST_F(TestHbMemGetShareInfoWithVaddr,hbmem_loop_call){
			for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
				setup_share(1,1,1);
				if(strcmp(mHbmemBufFlag,"com") == 0){
					EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_out_buf.virt_addr,&client_cnt),0);
					EXPECT_EQ(client_cnt,2);
				}
				else if(strcmp(mHbmemBufFlag,"graph") == 0){
					for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
						EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)graph_out_buf.virt_addr[m_j],&client_cnt),0);
						EXPECT_EQ(client_cnt,2);
					}
				}
				teardown_share(1,1,1);
			}
		}

		//import before get share info
		TEST_F(TestHbMemGetShareInfoWithVaddr,hbmem_import_before_get){
			setup_share(1,1,0);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_in_buf.virt_addr,&client_cnt),0);
				EXPECT_EQ(client_cnt,1);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_i = 0; m_i < graph_in_buf.plane_cnt; m_i++){
					EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)graph_in_buf.virt_addr[m_i],&client_cnt),0);
					EXPECT_EQ(client_cnt,1);
				}
			}
			teardown_share(1,1,0);
		}

		//free after get share info
		TEST_F(TestHbMemGetShareInfoWithVaddr,hbmem_free_after_get){
			setup_share(1,1,1);
			teardown_share(0,1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_out_buf.virt_addr,&client_cnt),HB_MEM_ERR_INVALID_VADDR);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_i = 0; m_i < graph_in_buf.plane_cnt; m_i++){
					EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)graph_out_buf.virt_addr[m_i],&client_cnt),HB_MEM_ERR_INVALID_VADDR);
				}
			}
			teardown_share(1,0,0);
		}

		//continuous get share info
		TEST_F(TestHbMemGetShareInfoWithVaddr,hbmem_continuous_get){
			setup_share(1,1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_out_buf.virt_addr,&client_cnt),0);
				EXPECT_EQ(client_cnt,2);
				EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_out_buf.virt_addr,&client_cnt),0);
				EXPECT_EQ(client_cnt,2);
				EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_out_buf.virt_addr,&client_cnt),0);
				EXPECT_EQ(client_cnt,2);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_i = 0; m_i < graph_in_buf.plane_cnt; m_i++){
					EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)graph_out_buf.virt_addr[m_i],&client_cnt),0);
					EXPECT_EQ(client_cnt,2);
					EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)graph_out_buf.virt_addr[m_i],&client_cnt),0);
					EXPECT_EQ(client_cnt,2);
					EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)graph_out_buf.virt_addr[m_i],&client_cnt),0);
					EXPECT_EQ(client_cnt,2);
				}
			}
			teardown_share(1,1,1);
		}

		//close after get share info
		TEST_F(TestHbMemGetShareInfoWithVaddr,hbmem_close_after_get){
			setup_share(1,1,1);
			teardown_share(1,1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)com_out_buf.virt_addr,&client_cnt),HB_MEM_ERR_MODULE_NOT_FOUND);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_i = 0; m_i < graph_in_buf.plane_cnt; m_i++){
					EXPECT_EQ(hb_mem_get_share_info_with_vaddr((uint64_t)graph_out_buf.virt_addr[m_i],&client_cnt),HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}
	} //namespace
} //namespace
