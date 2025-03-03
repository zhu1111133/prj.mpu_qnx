/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <gtest/gtest.h>
#include <hb_mem_mgr.h>
#include <hb_mem_err.h>
#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <stdlib.h>
#include <pthread.h>

#include "../include/common.h"

#define QUEUE_SLOT_CNT 10000				//Number of memory queue elements

namespace hb_mem_queue_test{
	namespace test{
		class TestHbMemQueueBuf: public :: testing::Test{
		protected:
			TestHbMemQueueBuf(){

			}
			~TestHbMemQueueBuf(){

			}

			hb_mem_common_buf_t g_com_buf_0 = {0,};
			hb_mem_common_buf_t g_com_buf_1 = {0,};
			hb_mem_buf_queue_t g_queue = {0,};
			int32_t hbmem_num = 10;

			int64_t timeout = 0;                            //Timeout
			int32_t slot = 0;                                   //Memory queue element index
			int64_t flag = HB_MEM_USAGE_CPU_READ_OFTEN;     //Memory allocation properties
			uint64_t size = 100 * 1024 * 1024;                     //Total buffer siz1

			hb_mem_common_buf_t queue_com_buf = {0,};
			hb_mem_common_buf_t tt = {0,};
			hb_mem_buf_queue_t queue = {0,};

			void MySetUp(){
				hb_mem_module_open();
				hb_mem_alloc_com_buf(size,flag,&queue_com_buf);
			}
			void MyFreeAndClose(){
				hb_mem_free_buf(queue_com_buf.fd);
				hb_mem_destroy_buf_queue(&queue);
				hb_mem_module_close();
			}

			void setup_queue(uint32_t m_module,uint32_t m_create,uint32_t m_dq){
				if (m_module == 1){
					EXPECT_EQ(hb_mem_module_open(),0);
					EXPECT_EQ(hb_mem_alloc_com_buf(size,flag,&g_com_buf_0),0);
				}
				if (m_create == 1){
					g_queue.count = hbmem_num;
					g_queue.item_size = sizeof(g_com_buf_0);
					EXPECT_EQ(hb_mem_create_buf_queue(&g_queue),0);
				}
				if (m_dq == 1){
					EXPECT_EQ(hb_mem_dequeue_buf(&g_queue,&slot,(void *)&g_com_buf_1,timeout),0);
				}
			}

			void teardown_queue(uint32_t m_module,uint32_t m_destroy){
				if (m_destroy == 1){
					hb_mem_destroy_buf_queue(&g_queue);
				}
				if (m_module == 1){
					EXPECT_EQ(hb_mem_free_buf(g_com_buf_0.fd),0);
					hb_mem_module_close();
				}
			}
		};

		//normal
		TEST_F(TestHbMemQueueBuf,hb_mem_queue_buf_normal){
			MySetUp();
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(queue_com_buf);
			hb_mem_create_buf_queue(&queue);
			hb_mem_dequeue_buf(&queue, &slot, (void *)&tt, timeout);
			EXPECT_EQ(hb_mem_queue_buf(&queue, slot, (void *)&queue_com_buf),0);
			MyFreeAndClose();
		}

		//queue = NULL
		TEST_F(TestHbMemQueueBuf,hb_mem_queue_buf_queue_null){
			MySetUp();
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(queue_com_buf);
			hb_mem_create_buf_queue(&queue);
			hb_mem_dequeue_buf(&queue,&slot,(void *)&tt,timeout);
			EXPECT_EQ(hb_mem_queue_buf(NULL,slot,(void *)&queue_com_buf),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose();
		}

		//slot = -1
		TEST_F(TestHbMemQueueBuf,hb_mem_queue_buf_slot__1){
			MySetUp();
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(queue_com_buf);
			hb_mem_create_buf_queue(&queue);
			hb_mem_dequeue_buf(&queue,&slot,(void *)&tt,timeout);
			slot = -1;
			EXPECT_EQ(hb_mem_queue_buf(&queue,slot,(void *)&queue_com_buf),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose();
		}

		//slot = slot_invalid (非deq所得)
		TEST_F(TestHbMemQueueBuf,hb_mem_queue_buf_slot_invalid){
			MySetUp();
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(queue_com_buf);
			hb_mem_create_buf_queue(&queue);
			hb_mem_dequeue_buf(&queue,&slot,(void *)&tt,timeout);
			slot += 1;
			EXPECT_EQ(hb_mem_queue_buf(&queue,slot,(void *)&queue_com_buf),HB_MEM_ERR_QUEUE_WRONG_SLOT);
			MyFreeAndClose();
		}

		//buf = NULL
		TEST_F(TestHbMemQueueBuf,hb_mem_queue_buf_buf_null){
			MySetUp();
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(queue_com_buf);
			hb_mem_create_buf_queue(&queue);
			hb_mem_dequeue_buf(&queue,&slot,(void *)&tt,timeout);
			EXPECT_EQ(hb_mem_queue_buf(&queue,slot,NULL),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose();
		}

		//flow test
		//all flow path loop call
		TEST_F(TestHbMemQueueBuf,hbmem_loop_call){
			for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
				setup_queue(1,1,1);
				EXPECT_EQ(hb_mem_queue_buf(&g_queue,slot,(void *)&g_com_buf_0),0);
				teardown_queue(1,1);
			}
		}

		//no open
		TEST_F(TestHbMemQueueBuf,hbmem_noopen){
			g_queue.count = hbmem_num;
			g_queue.item_size = sizeof(g_com_buf_0);
			EXPECT_EQ(hb_mem_queue_buf(&g_queue,slot,(void *)&g_com_buf_0),HB_MEM_ERR_MODULE_NOT_FOUND);
		}

		//no create
		TEST_F(TestHbMemQueueBuf,hbmem_nocreate){
			setup_queue(1,0,0);
			g_queue.count = hbmem_num;
			g_queue.item_size = sizeof(g_com_buf_0);
			EXPECT_EQ(hb_mem_queue_buf(&g_queue,slot,(void *)&g_com_buf_0),HB_MEM_ERR_QUEUE_NOT_FOUND);
			teardown_queue(1,0);
		}

		//no dequeue
		TEST_F(TestHbMemQueueBuf,hbmem_nodequeue){
			setup_queue(1,1,0);
			EXPECT_EQ(hb_mem_queue_buf(&g_queue,slot,(void *)&g_com_buf_0),HB_MEM_ERR_QUEUE_WRONG_SLOT);
			teardown_queue(1,1);
		}

		//continuous queue
		TEST_F(TestHbMemQueueBuf,hbmem_continuous_queue){
			setup_queue(1,1,1);
			EXPECT_EQ(hb_mem_queue_buf(&g_queue,slot,(void *)&g_com_buf_0),0);
			EXPECT_EQ(hb_mem_queue_buf(&g_queue,slot,(void *)&g_com_buf_0),HB_MEM_ERR_QUEUE_WRONG_SLOT);
			teardown_queue(1,1);
		}

		//destroy after queue
		TEST_F(TestHbMemQueueBuf,hbmem_destroy_after_queue){
			setup_queue(1,1,1);
			teardown_queue(0,1);
			EXPECT_EQ(hb_mem_queue_buf(&g_queue,slot,(void *)&g_com_buf_0),HB_MEM_ERR_QUEUE_NOT_FOUND);
			teardown_queue(1,0);
		}

		//close after queue
		TEST_F(TestHbMemQueueBuf,hbmem_close_after_queue){
			setup_queue(1,1,1);
			teardown_queue(1,1);
			EXPECT_EQ(hb_mem_queue_buf(&g_queue,slot,(void *)&g_com_buf_0),HB_MEM_ERR_MODULE_NOT_FOUND);
		}
	}
}
