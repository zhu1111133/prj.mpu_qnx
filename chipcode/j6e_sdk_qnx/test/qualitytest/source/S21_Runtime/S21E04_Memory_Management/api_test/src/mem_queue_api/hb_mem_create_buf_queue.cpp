/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <gtest/gtest.h>
#include <hb_mem_mgr.h>
#include <hb_mem_err.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <stdlib.h>
#include <unistd.h>

#include "../include/common.h"

#define QUEUE_SLOT_CNT  10000

namespace hb_mem_queue_test{
	namespace test{
		class TestHbMemCreateBufQueue: public :: testing::Test{
		protected:
			TestHbMemCreateBufQueue(){

			}
			~TestHbMemCreateBufQueue(){

			}

			hb_mem_common_buf_t com_buf = {0,};
			hb_mem_buf_queue_t queue = {0,};
			int32_t hbmem_num = 10;

			void MySetUp(){
				hb_mem_module_open();
			}
			void MyFreeAndClose(){
				hb_mem_destroy_buf_queue(&queue);
				hb_mem_module_close();
			}
			void setup_create(){
				queue.count = hbmem_num;
				queue.item_size = sizeof(com_buf);
				EXPECT_EQ(hb_mem_module_open(),0);
			}

			void teardown_create(uint32_t m_module,uint32_t m_destroy){
				if (m_destroy == 1){
					hb_mem_destroy_buf_queue(&queue);
				}
				if (m_module == 1){
					hb_mem_module_close();
				}
			}
		};

		//Normal test
		TEST_F(TestHbMemCreateBufQueue,hb_mem_create_buf_queue_normal){
			MySetUp();
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(com_buf);
			EXPECT_EQ(hb_mem_create_buf_queue(&queue),0);
			MyFreeAndClose();
		}
		
		//queue = NULL
		TEST_F(TestHbMemCreateBufQueue,hb_mem_create_buf_queue_queue_null){
			MySetUp();
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(com_buf);
			EXPECT_EQ(hb_mem_create_buf_queue(NULL),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose();
		}

		//count = 0
		TEST_F(TestHbMemCreateBufQueue,hb_mem_create_buf_queue_count_0){
			MySetUp();
			queue.count = 0;
			queue.item_size = sizeof(com_buf);
			EXPECT_EQ(hb_mem_create_buf_queue(&queue),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose();
		}

		//size = 0
		TEST_F(TestHbMemCreateBufQueue,hb_mem_create_buf_queue_size_0){
			MySetUp();
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = 0;
			EXPECT_EQ(hb_mem_create_buf_queue(&queue),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose();
		}

		//flow test
		//all flow path loop call
		TEST_F(TestHbMemCreateBufQueue,hbmem_loop_call){
			for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
				setup_create();
				EXPECT_EQ(hb_mem_create_buf_queue(&queue),0);
				teardown_create(1,0);
			}
		}

		//module no open
		TEST_F(TestHbMemCreateBufQueue,hbmem_noopen){
			queue.count = hbmem_num;
			queue.item_size = sizeof(com_buf);
			EXPECT_EQ(hb_mem_create_buf_queue(&queue),HB_MEM_ERR_MODULE_NOT_FOUND);
		}
		
		//continuous create
		TEST_F(TestHbMemCreateBufQueue,hbmem_continuous_create){
			setup_create();
			EXPECT_EQ(hb_mem_create_buf_queue(&queue),0);
			EXPECT_EQ(hb_mem_create_buf_queue(&queue),HB_MEM_ERR_QUEUE_ALREADY_EXIST);
			teardown_create(1,1);
		}
		
		//close after create
		TEST_F(TestHbMemCreateBufQueue,hbmem_close_create){
			setup_create();
			teardown_create(1,0);
			EXPECT_EQ(hb_mem_create_buf_queue(&queue),HB_MEM_ERR_MODULE_NOT_FOUND);          
		}
	}
}
