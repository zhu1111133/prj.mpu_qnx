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

#define QUEUE_SLOT_CNT  10000

namespace hb_mem_queue_test{
	namespace test{
		class TestHbMemRequestBuf: public :: testing::Test{
		protected:
			TestHbMemRequestBuf(){

			}
			~TestHbMemRequestBuf(){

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
			hb_mem_common_buf_t queue_com_buf_in_t[1000] = {0, };
			hb_mem_common_buf_t queue_com_buf_out_t[1000] = {0, };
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

			void setup_request(uint32_t m_module,uint32_t m_create,uint32_t m_q){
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
			}

			void teardown_request(uint32_t m_module,uint32_t m_destroy){
				if (m_destroy == 1){
					EXPECT_EQ(hb_mem_destroy_buf_queue(&g_queue),0);
				}
				if (m_module == 1){
					EXPECT_EQ(hb_mem_free_buf(g_com_buf_in.fd),0);
					EXPECT_EQ(hb_mem_module_close(),0);
				}
			}
		};

		//timeout == -1
		TEST_F(TestHbMemRequestBuf,hb_mem_request_buf_timeout__1){
			MySetUp();
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(queue_com_buf_in);
			hb_mem_create_buf_queue(&queue);
			timeout = -1;
			hb_mem_dequeue_buf(&queue,&slot,(void *)&tt,timeout);
			hb_mem_queue_buf(&queue,slot,(void *)&queue_com_buf_in);
			EXPECT_EQ(hb_mem_request_buf(&queue,&slot,(void *)&queue_com_buf_out,timeout),0);
			MyContrastInOut(&queue_com_buf_in,&queue_com_buf_out);
			MyFreeAndClose();
		}

		//timeout == 0
		TEST_F(TestHbMemRequestBuf,hb_mem_request_buf_timeout_0){
			MySetUp();
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(queue_com_buf_in);
			hb_mem_create_buf_queue(&queue);
			hb_mem_dequeue_buf(&queue,&slot,(void *)&tt,timeout);
			hb_mem_queue_buf(&queue,slot,(void *)&queue_com_buf_in);
			EXPECT_EQ(hb_mem_request_buf(&queue,&slot,(void *)&queue_com_buf_out,timeout),0);
			MyContrastInOut(&queue_com_buf_in,&queue_com_buf_out);
			MyFreeAndClose();
		}

		//timeout == 100
		TEST_F(TestHbMemRequestBuf,hb_mem_request_buf_timeout_100){
			MySetUp();
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(queue_com_buf_in);
			hb_mem_create_buf_queue(&queue);;
			timeout = 100;
			hb_mem_dequeue_buf(&queue,&slot,(void *)&tt,timeout);
			hb_mem_queue_buf(&queue,slot,(void *)&queue_com_buf_in);
			EXPECT_EQ(hb_mem_request_buf(&queue,&slot,(void *)&queue_com_buf_out,timeout),0);
			MyContrastInOut(&queue_com_buf_in,&queue_com_buf_out);
			MyFreeAndClose();
		}

		//queue == NULL
		TEST_F(TestHbMemRequestBuf,hb_mem_request_buf_timeout_null){
			MySetUp();
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(queue_com_buf_in);
			hb_mem_create_buf_queue(&queue);
			hb_mem_dequeue_buf(&queue,&slot,(void *)&tt,timeout);
			hb_mem_queue_buf(&queue,slot,(void *)&queue_com_buf_in);
			EXPECT_EQ(hb_mem_request_buf(NULL,&slot,(void *)&queue_com_buf_out,timeout),HB_MEM_ERR_INVALID_PARAMS);
			//MyContrastInOut(&queue_com_buf_in,&queue_com_buf_out);
			MyFreeAndClose();
		}

		//slot == NULL
		TEST_F(TestHbMemRequestBuf,hb_mem_request_buf_slot_null){
			MySetUp();
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(queue_com_buf_in);
			hb_mem_create_buf_queue(&queue);
			hb_mem_dequeue_buf(&queue,&slot,(void *)&tt,timeout);
			hb_mem_queue_buf(&queue,slot,(void *)&queue_com_buf_in);
			EXPECT_EQ(hb_mem_request_buf(&queue,NULL,(void *)&queue_com_buf_out,timeout),HB_MEM_ERR_INVALID_PARAMS);
			//MyContrastInOut(&queue_com_buf_in,&queue_com_buf_out);
			MyFreeAndClose();
		}

		//buff == NULL
		TEST_F(TestHbMemRequestBuf,hb_mem_request_buf_buf_null){
			MySetUp();
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(queue_com_buf_in);
			hb_mem_create_buf_queue(&queue);
			hb_mem_dequeue_buf(&queue,&slot,(void *)&tt,timeout);
			hb_mem_queue_buf(&queue,slot,(void *)&queue_com_buf_in);
			EXPECT_EQ(hb_mem_request_buf(&queue,&slot,NULL,timeout),HB_MEM_ERR_INVALID_PARAMS);
			//MyContrastInOut(&queue_com_buf_in,&queue_com_buf_out);
			MyFreeAndClose();
		}

		//flow test
		//all flow path loop call
		TEST_F(TestHbMemRequestBuf,hbmem_loop_call){
			for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
				setup_request(1,1,1);
				EXPECT_EQ(hb_mem_request_buf(&g_queue,&slot,(void *)&g_com_buf_out,timeout),0);
				teardown_request(1,1);
			}
		}

		//request before module no open
		TEST_F(TestHbMemRequestBuf,hbmem_noopen){
			g_queue.count = hbmem_num;
			g_queue.item_size = sizeof(g_com_buf_in);
			EXPECT_EQ(hb_mem_request_buf(&g_queue,&slot,(void *)&g_com_buf_out,timeout),HB_MEM_ERR_MODULE_NOT_FOUND);
		}

		//request before no queue
		TEST_F(TestHbMemRequestBuf,hbmem_noqueue){
			setup_request(1,1,0);
			EXPECT_EQ(hb_mem_request_buf(&g_queue,&slot,(void *)&g_com_buf_out,timeout),HB_MEM_ERR_QUEUE_NO_AVAILABLE_SLOT);
			teardown_request(1,1);
		}

		//continuous request
		TEST_F(TestHbMemRequestBuf,hbmem_continuous_request){
			setup_request(1,1,1);
			EXPECT_EQ(hb_mem_request_buf(&g_queue,&slot,(void *)&g_com_buf_out,timeout),0);
			EXPECT_EQ(hb_mem_request_buf(&g_queue,&slot,(void *)&g_com_buf_out,timeout),HB_MEM_ERR_QUEUE_NO_AVAILABLE_SLOT);
			teardown_request(1,1);
		}

		//destroy after request
		TEST_F(TestHbMemRequestBuf,hbmem_destroy_after_request){
			setup_request(1,1,1);
			teardown_request(0,1);
			EXPECT_EQ(hb_mem_request_buf(&g_queue,&slot,(void *)&g_com_buf_out,timeout),HB_MEM_ERR_QUEUE_NOT_FOUND);
			teardown_request(1,0);
		}

		//close after request
		TEST_F(TestHbMemRequestBuf,hbmem_close_after_request){
			setup_request(1,1,1);
			teardown_request(1,1);
			EXPECT_EQ(hb_mem_request_buf(&g_queue,&slot,(void *)&g_com_buf_out,timeout),HB_MEM_ERR_MODULE_NOT_FOUND);
		}
	}
}
