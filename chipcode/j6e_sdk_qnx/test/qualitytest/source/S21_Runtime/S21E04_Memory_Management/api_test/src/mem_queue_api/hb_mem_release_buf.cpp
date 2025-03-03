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

#define QUEUE_SLOT_CNT 10000                               //Number of memory queue elements

namespace hb_mem_queue_test{
	namespace test{
		class TestHbMemReleaseBuf: public :: testing::Test{
		protected:
			TestHbMemReleaseBuf(){

			}
			~TestHbMemReleaseBuf(){

			}

			hb_mem_common_buf_t g_com_buf_in = {0,};
			hb_mem_common_buf_t g_com_buf_out = {0,};
			hb_mem_common_buf_t g_deq_buf = {0,};
			hb_mem_buf_queue_t g_queue = {0,};
			int32_t hbmem_num = 10;

			int64_t timeout = 0;                            //Timeout
			int32_t slot = 0;                                   //Memory queue element index    

			int64_t flag = HB_MEM_USAGE_CPU_READ_OFTEN;     //Memory allocation properties
			uint64_t size = 100 * 1024 * 1024;                     //Total buffer size

			hb_mem_common_buf_t queue_com_buf_in = {0,};
			hb_mem_common_buf_t queue_com_buf_out = {0,};
			hb_mem_common_buf_t tt = {0,};
			hb_mem_buf_queue_t queue = {0,};

			void MySetUp(){
				hb_mem_module_open();
				hb_mem_alloc_com_buf(size, flag, &queue_com_buf_in);
			}
			void MyFreeAndClose(){
				hb_mem_free_buf(queue_com_buf_in.fd);
				hb_mem_destroy_buf_queue(&queue);
				hb_mem_module_close();
			}

			void MyContrastInOut(hb_mem_common_buf_t *in_buf,hb_mem_common_buf_t *out_buf){
				ASSERT_EQ(in_buf->fd, out_buf->fd); // It may be same in differe process
				ASSERT_EQ(in_buf->share_id, out_buf->share_id);
				ASSERT_EQ(in_buf->flags, out_buf->flags);
				ASSERT_EQ(in_buf->size, out_buf->size);
				ASSERT_EQ(in_buf->virt_addr, out_buf->virt_addr); // It may be same in differe process
				ASSERT_EQ(in_buf->phys_addr, out_buf->phys_addr);
				ASSERT_EQ(in_buf->offset, out_buf->offset);
			}

			void setup_release(uint32_t m_module,uint32_t m_create,uint32_t m_q,uint32_t m_req){
				if (m_module == 1){
					EXPECT_EQ(hb_mem_module_open(),0);
					EXPECT_EQ(hb_mem_alloc_com_buf(size,flag,&g_com_buf_in),0);
				}
				if (m_create == 1){
					g_queue.count = hbmem_num;
					g_queue.item_size = sizeof(g_com_buf_in);
					EXPECT_EQ(hb_mem_create_buf_queue(&g_queue),0);
					EXPECT_EQ(hb_mem_dequeue_buf(&g_queue,&slot,(void *)&g_deq_buf,timeout),0);
				}
				if (m_q == 1){
					EXPECT_EQ(hb_mem_queue_buf(&g_queue,slot,(void *)&g_com_buf_in),0);
				}
				if (m_req == 1){
					EXPECT_EQ(hb_mem_request_buf(&g_queue,&slot,(void *)&g_com_buf_out,timeout),0);
				}
			}

			void teardown_release(uint32_t m_module,uint32_t m_destroy){
				if (m_destroy == 1){
					EXPECT_EQ(hb_mem_destroy_buf_queue(&g_queue),0);
				}
				if (m_module == 1){
					EXPECT_EQ(hb_mem_free_buf(g_com_buf_in.fd),0);
					EXPECT_EQ(hb_mem_module_close(),0);
				}
			}
		};

		//release buf
		TEST_F(TestHbMemReleaseBuf,hb_mem_release_buf_normal){
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(queue_com_buf_in);
			MySetUp();
			hb_mem_create_buf_queue(&queue);
			hb_mem_dequeue_buf(&queue,&slot,(void *)&tt,timeout);
			hb_mem_queue_buf(&queue,slot,(void *)&queue_com_buf_in);
			hb_mem_request_buf(&queue,&slot,(void *)&queue_com_buf_out,timeout);
			MyContrastInOut(&queue_com_buf_in,&queue_com_buf_out);
			EXPECT_EQ(hb_mem_release_buf(&queue,slot),0);
			MyFreeAndClose();
		}

		//release buf  queue == NULL
		TEST_F(TestHbMemReleaseBuf,hb_mem_release_buf_timeout_queue_null){
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(queue_com_buf_in);
			MySetUp();
			hb_mem_create_buf_queue(&queue);
			hb_mem_dequeue_buf(&queue,&slot,(void *)&tt,timeout);
			hb_mem_queue_buf(&queue,slot,(void *)&queue_com_buf_in);
			hb_mem_request_buf(&queue,&slot,(void *)&queue_com_buf_out,timeout);
			MyContrastInOut(&queue_com_buf_in,&queue_com_buf_out);
			EXPECT_EQ(hb_mem_release_buf(NULL,slot),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose();
		}

		//release buf  slot = -1
		TEST_F(TestHbMemReleaseBuf,hb_mem_release_buf_timeout_slot_1){
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(queue_com_buf_in);
			MySetUp();
			hb_mem_create_buf_queue(&queue);
			hb_mem_dequeue_buf(&queue,&slot,(void *)&tt,timeout);
			hb_mem_queue_buf(&queue,slot,(void *)&queue_com_buf_in);
			hb_mem_request_buf(&queue,&slot,(void *)&queue_com_buf_out,timeout);
			MyContrastInOut(&queue_com_buf_in,&queue_com_buf_out);
			slot = -1;
			EXPECT_EQ(hb_mem_release_buf(&queue,slot),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose();
		}

		//release buf slot = slot_invalid(Non request income)
		TEST_F(TestHbMemReleaseBuf,hb_mem_release_buf_invalid_slot){
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(queue_com_buf_in);
			MySetUp();
			hb_mem_create_buf_queue(&queue);
			hb_mem_dequeue_buf(&queue,&slot,(void *)&tt,timeout);
			hb_mem_queue_buf(&queue,slot,(void *)&queue_com_buf_in);
			hb_mem_request_buf(&queue,&slot,(void *)&queue_com_buf_out,timeout);
			MyContrastInOut(&queue_com_buf_in,&queue_com_buf_out);
			slot += 1;
			EXPECT_EQ(hb_mem_release_buf(&queue,slot),HB_MEM_ERR_QUEUE_WRONG_SLOT);
			MyFreeAndClose();
		}

		//flow test
		//all flow path loop call
		TEST_F(TestHbMemReleaseBuf,hbmem_loop_call){
			for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
				setup_release(1,1,1,1);
				EXPECT_EQ(hb_mem_release_buf(&g_queue,slot),0);
				teardown_release(1,1);
			}
		}

		//no open
		TEST_F(TestHbMemReleaseBuf,hbmem_noopen){
			g_queue.count = hbmem_num;
			g_queue.item_size = sizeof(g_com_buf_in);
			EXPECT_EQ(hb_mem_release_buf(&g_queue,slot),HB_MEM_ERR_MODULE_NOT_FOUND);
		}

		//no release
		TEST_F(TestHbMemReleaseBuf,hbmem_norequest){
			setup_release(1,1,1,0);
			EXPECT_EQ(hb_mem_release_buf(&g_queue,slot),HB_MEM_ERR_QUEUE_WRONG_SLOT);
			teardown_release(1,1);
		}

		//continuous release
		TEST_F(TestHbMemReleaseBuf,hbmem_continuous_release){
			setup_release(1,1,1,1);
			EXPECT_EQ(hb_mem_release_buf(&g_queue,slot),0);
			EXPECT_EQ(hb_mem_release_buf(&g_queue,slot),HB_MEM_ERR_QUEUE_WRONG_SLOT);
			teardown_release(1,1);
		}

		//destroy after release
		TEST_F(TestHbMemReleaseBuf,hbmem_destroy_after_release){
			setup_release(1,1,1,1);
			teardown_release(0,1);
			EXPECT_EQ(hb_mem_release_buf(&g_queue,slot),HB_MEM_ERR_QUEUE_NOT_FOUND);
			teardown_release(1,0);
		}

		//close after release
		TEST_F(TestHbMemReleaseBuf,hbmem_close_after_release){
			setup_release(1,1,1,1);
			teardown_release(1,1);
			EXPECT_EQ(hb_mem_release_buf(&g_queue,slot),HB_MEM_ERR_MODULE_NOT_FOUND);
		}
	}
}
