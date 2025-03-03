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

#define QUEUE_SLOT_CNT 10000				//Number of memory queue elements

namespace hb_mem_queue_test{
	namespace test{
		class TestHbMemDestroyBufQueue: public :: testing::Test{
		protected:
			TestHbMemDestroyBufQueue(){
			}
			~TestHbMemDestroyBufQueue(){
			}

			hb_mem_common_buf_t com_buf = {0,};
			hb_mem_buf_queue_t queue = {0,};
			void MySetUp(){
				hb_mem_module_open();
			}
			void MyFreeAndClose(){
				hb_mem_module_close();
			}
			int32_t hbmem_num = 10;
			void setup_destroy(uint32_t m_module,uint32_t m_create){
				if (m_module == 1){
					EXPECT_EQ(hb_mem_module_open(),0);
				}
				if (m_create == 1){
					queue.count = hbmem_num;
					queue.item_size = sizeof(com_buf);
					EXPECT_EQ(hb_mem_create_buf_queue(&queue),0);
				}
			}

			void teardown_destroy(){
				hb_mem_module_close();
			}

		};
		//Normal test
		TEST_F(TestHbMemDestroyBufQueue,hb_mem_destroy_buf_queue_normal){
			MySetUp();
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(com_buf);
			hb_mem_create_buf_queue(&queue);
			EXPECT_EQ(hb_mem_destroy_buf_queue(&queue),0);
			MyFreeAndClose();
		}

		//queue = NULL
		TEST_F(TestHbMemDestroyBufQueue,hb_mem_destroy_buf_queue_null){
			MySetUp();
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(com_buf);
			hb_mem_create_buf_queue(&queue);
			EXPECT_EQ(hb_mem_destroy_buf_queue(NULL),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose();
		}

		static hb_mem_buf_queue_t queue_invaid = {0};
		//queue = invalid_queue （非create）
		TEST_F(TestHbMemDestroyBufQueue,hb_mem_destroy_buf_queue_invalid_queue){
			MySetUp();

			queue_invaid.count = QUEUE_SLOT_CNT;
			queue_invaid.item_size = sizeof(com_buf);
			hb_mem_create_buf_queue(&queue);
			EXPECT_EQ(hb_mem_destroy_buf_queue(&queue_invaid),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose();
		}

		//flow test
		//all flow path loop call
		TEST_F(TestHbMemDestroyBufQueue,hbmem_loop_call){
			for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
				setup_destroy(1,1);
				EXPECT_EQ(hb_mem_destroy_buf_queue(&queue),0);
				teardown_destroy();
			}
		}

		//queue = NULL
		TEST_F(TestHbMemDestroyBufQueue,hbmem_noopen){
			queue.count = hbmem_num;
			queue.item_size = sizeof(com_buf);
			EXPECT_EQ(hb_mem_destroy_buf_queue(&queue),HB_MEM_ERR_MODULE_NOT_FOUND);
		}

		//no create
		TEST_F(TestHbMemDestroyBufQueue,hbmem_nocreate){
			setup_destroy(1,0);
			EXPECT_EQ(hb_mem_destroy_buf_queue(&queue),HB_MEM_ERR_INVALID_PARAMS);
			teardown_destroy();
		}

		//continuous destroy
		TEST_F(TestHbMemDestroyBufQueue,hbmem_continuous_destroy){
			setup_destroy(1,1);
			EXPECT_EQ(hb_mem_destroy_buf_queue(&queue),0);
			EXPECT_EQ(hb_mem_destroy_buf_queue(&queue),HB_MEM_ERR_INVALID_PARAMS);
			teardown_destroy();
		}

		//close after destroy
		TEST_F(TestHbMemDestroyBufQueue,hbmem_close_after_destroy){
			setup_destroy(1,1);
			teardown_destroy();
			EXPECT_EQ(hb_mem_destroy_buf_queue(&queue),HB_MEM_ERR_MODULE_NOT_FOUND);
		}
	}
}