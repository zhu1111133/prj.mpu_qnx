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

#define PID_NUM		16

namespace hb_mem_share_test{
        namespace test{

		class TestHbMemGetBufferProcessInfoWithShareId: public :: testing::Test{
		protected:
			TestHbMemGetBufferProcessInfoWithShareId(){
			// You can do set-up work for each test here.
			}
			~TestHbMemGetBufferProcessInfoWithShareId(){
			// You can do clean-up work that doesn't throw exceptions here.
			}

			uint64_t size = 1024 * 1024 * 10;
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			hb_mem_common_buf_t com_in_buf = {0, };
			hb_mem_common_buf_t com_out_buf = {0, };
			int32_t width = 1920;
			int32_t height = 1080;
			int32_t format = MEM_PIX_FMT_YUV420P;
			int64_t stride = 0;
			int64_t vstride = 0;
			hb_mem_graphic_buf_t graph_in_buf = {0, };
			hb_mem_graphic_buf_t graph_out_buf = {0, };
			int32_t pid[PID_NUM];
			int32_t ret_num = 0;
			int32_t hbmem_num = 10;

			void MyOpenAndAlloc(int flag){
				hb_mem_module_open();
				if(flag == 0) {
					hb_mem_alloc_com_buf(size,flags,&com_in_buf);
				}
				else if(flag == 1) {
					hb_mem_alloc_graph_buf(width,height,format,flags,stride,vstride,&graph_in_buf);
				}
			}

			void MyFreeAndClose(int flag){
				if(flag == 0) {
					hb_mem_free_buf(com_in_buf.fd);
				}
				else if(flag == 1) {
					hb_mem_free_buf(graph_in_buf.fd[0]);
				}
				hb_mem_module_close();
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

		//入参share_id正常测试，值为com_buf,alloc/import的share_id，plane个share_id都需要测试
		TEST_F(TestHbMemGetBufferProcessInfoWithShareId,shareid_get_com_buf){
			MyOpenAndAlloc(0);
			EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(com_in_buf.share_id, pid, PID_NUM, &ret_num),0);
			hb_mem_import_com_buf(&com_in_buf,&com_out_buf);
			EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(com_out_buf.share_id, pid, PID_NUM, &ret_num),0);
			hb_mem_free_buf(com_out_buf.fd);
			MyFreeAndClose(0);
		}

		//入参share_id正常测试，值为graph_buf,alloc/import的share_id，plane个share_id都需要测试
		TEST_F(TestHbMemGetBufferProcessInfoWithShareId,shareid_graph_buf){
			MyOpenAndAlloc(1);
			for (int i = 0; i < graph_in_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(graph_in_buf.share_id[i], pid, PID_NUM, &ret_num),0);
			}
			hb_mem_import_graph_buf(&graph_in_buf,&graph_out_buf);
			for (int i = 0; i < graph_out_buf.plane_cnt; i++) {
				EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(graph_out_buf.share_id[i], pid, PID_NUM, &ret_num),0);
			}
			hb_mem_free_buf(graph_out_buf.fd[0]);
			MyFreeAndClose(1);
		}

		//入参share_id异常测试，值为0
		TEST_F(TestHbMemGetBufferProcessInfoWithShareId,shareid_shareid_0){
			MyOpenAndAlloc(0);
			EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(0, pid, PID_NUM, &ret_num),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose(0);
		}

		//入参share_id异常测试，值为-1
		TEST_F(TestHbMemGetBufferProcessInfoWithShareId,shareid_shareid__1){
			MyOpenAndAlloc(0);
			EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(-1, pid, PID_NUM, &ret_num),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose(0);
		}

		//入参share_id异常测试，值为非alloc/import buf的share_id
		TEST_F(TestHbMemGetBufferProcessInfoWithShareId,shareid_illegal_buf_vaddr){
			MyOpenAndAlloc(0);
			hb_mem_common_buf_t com_in_buf_1 = {0, };
			EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id((com_in_buf_1.share_id), pid, PID_NUM, &ret_num),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose(0);
		}

		//入参pid异常测试，值为NULL
		TEST_F(TestHbMemGetBufferProcessInfoWithShareId,shareid_pid_null){
			MyOpenAndAlloc(0);
			EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id((com_in_buf.share_id), NULL, PID_NUM, &ret_num),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose(0);
		}

		//入参num异常测试，值为0
		TEST_F(TestHbMemGetBufferProcessInfoWithShareId,shareid_num_0){
			MyOpenAndAlloc(0);
			EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id((com_in_buf.share_id), pid, 0, &ret_num),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose(0);
		}

		//入参num异常测试，值为-1
		TEST_F(TestHbMemGetBufferProcessInfoWithShareId,shareid_num__1){
			MyOpenAndAlloc(0);
			EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id((com_in_buf.share_id), pid, -1, &ret_num),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose(0);
		}

		//入参num异常测试，值为17
		TEST_F(TestHbMemGetBufferProcessInfoWithShareId,shareid_num_17){
			MyOpenAndAlloc(0);
			EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id((com_in_buf.share_id), pid, 17, &ret_num),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose(0);
		}

		//入参ret_num异常测试，值为NULL
		TEST_F(TestHbMemGetBufferProcessInfoWithShareId,shareid_ret_num_null){
			MyOpenAndAlloc(0);
			EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id((com_in_buf.share_id), pid, PID_NUM, NULL),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose(0);
		}

		//flow test
		//no open
		TEST_F(TestHbMemGetBufferProcessInfoWithShareId,hbmem_noopen){
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(com_in_buf.share_id,pid,PID_NUM,&ret_num),HB_MEM_ERR_INVALID_PARAMS);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(graph_in_buf.share_id[m_j],pid,PID_NUM,&ret_num),HB_MEM_ERR_INVALID_PARAMS);
				}
			}
		}

		//all flow path loop call
		TEST_F(TestHbMemGetBufferProcessInfoWithShareId,hbmem_loop_call){
			for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
				setup_share(1,1,1);
				if(strcmp(mHbmemBufFlag,"com") == 0){
					EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(com_in_buf.share_id,pid,PID_NUM,&ret_num),0);
					EXPECT_EQ(ret_num,1);
				}
				else if(strcmp(mHbmemBufFlag,"graph") == 0){
					for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
						EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(graph_in_buf.share_id[m_j],pid,PID_NUM,&ret_num),0);
						EXPECT_EQ(ret_num,1);
					}
				}
				teardown_share(1,1,1);
			}
		}

		//free after get
		TEST_F(TestHbMemGetBufferProcessInfoWithShareId,hbmem_free_after_get){
			setup_share(1,1,1);
			teardown_share(0,1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(com_in_buf.share_id,pid,PID_NUM,&ret_num),0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(graph_in_buf.share_id[m_j],pid,PID_NUM,&ret_num),0);
				}
			}
			teardown_share(1,0,0);
		}

		//alloc after continuous get
		TEST_F(TestHbMemGetBufferProcessInfoWithShareId,hbmem_alloc_after_continuous_get){
			setup_share(1,1,0);
			for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
				if(strcmp(mHbmemBufFlag,"com") == 0){
					EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(com_in_buf.share_id,pid,PID_NUM,&ret_num),0);
					EXPECT_EQ(ret_num,1);
				}
				else if(strcmp(mHbmemBufFlag,"graph") == 0){
					for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(graph_in_buf.share_id[m_j],pid,PID_NUM,&ret_num),0);
					EXPECT_EQ(ret_num,1);
					}
				}
			}
			teardown_share(1,1,0);
		}

		//import after continuous get
		TEST_F(TestHbMemGetBufferProcessInfoWithShareId,hbmem_import_after_continuous_get){
			setup_share(1,1,1);
			for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
				if(strcmp(mHbmemBufFlag,"com") == 0){
					EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(com_in_buf.share_id,pid,PID_NUM,&ret_num),0);
					EXPECT_EQ(ret_num,1);
				}
				else if(strcmp(mHbmemBufFlag,"graph") == 0){
					for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(graph_in_buf.share_id[m_j],pid,PID_NUM,&ret_num),0);
					EXPECT_EQ(ret_num,1);
					}
				}
			}
			teardown_share(1,1,1);
		}

		//close after get
		TEST_F(TestHbMemGetBufferProcessInfoWithShareId,hbmem_close_after_get){
			setup_share(1,1,1);
			teardown_share(1,1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(com_in_buf.share_id,pid,PID_NUM,&ret_num),HB_MEM_ERR_MODULE_NOT_FOUND);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(graph_in_buf.share_id[m_j],pid,PID_NUM,&ret_num),HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}

		//graph_buf,流程调用，流程为：open->alloc->get_info->import->get_info->free->close后再open->get->close
		TEST_F(TestHbMemGetBufferProcessInfoWithShareId,normal_flow){
			setup_share(1,1,1);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(com_in_buf.share_id,pid,PID_NUM,&ret_num),0);
				EXPECT_EQ(ret_num,1);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(graph_in_buf.share_id[m_j],pid,PID_NUM,&ret_num),0);
					EXPECT_EQ(ret_num,1);
				}
			}
			teardown_share(1,1,1);
			EXPECT_EQ(hb_mem_module_open(), 0);
			if(strcmp(mHbmemBufFlag,"com") == 0){
				EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(com_in_buf.share_id,pid,PID_NUM,&ret_num),0);
				EXPECT_EQ(ret_num,0);
			}
			else if(strcmp(mHbmemBufFlag,"graph") == 0){
				for (int32_t m_j = 0; m_j < graph_in_buf.plane_cnt; m_j++){
					EXPECT_EQ(hb_mem_get_buffer_process_info_with_share_id(graph_in_buf.share_id[m_j],pid,PID_NUM,&ret_num),0);
					EXPECT_EQ(ret_num,0);
				}
			}
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

	} //namespace
} //namespace
