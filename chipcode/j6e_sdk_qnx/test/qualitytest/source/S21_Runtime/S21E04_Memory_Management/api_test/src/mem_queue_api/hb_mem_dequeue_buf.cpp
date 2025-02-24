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

//#define test_api_func_case(format, ...) printf("\n%s[%d] [TESTCASE] func case: " format "\n", __func__, __LINE__, ##__VA_ARGS__)

#define QUEUE_SLOT_CNT  10000

namespace hb_mequeue_test{
	namespace test{
		class TestHbMemDequeueBuf: public :: testing::Test{
		protected:
			TestHbMemDequeueBuf(){

			}
			~TestHbMemDequeueBuf(){

			}

		public:
			int64_t m_timeout = 0;
			int32_t m_slot = 0;
			int64_t m_flag = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			uint64_t m_size = 100 * 1024 * 1024;
			int32_t hbmem_num = 10;

			int64_t timeout = 0;                            //Timeout
			int32_t slot = 0;                                   //Memory queue element index    

			hb_mem_common_buf_t com_buf = {0,};
			hb_mem_buf_queue_t queue = {0,};
			void MySetUp(){
				hb_mem_module_open();
			}

			void MyFreeAndClose(){
				hb_mem_destroy_buf_queue(&queue);
				hb_mem_module_close();
			}

			void setup_dequeue(uint32_t m_module,uint32_t m_create){
				if (m_module == 1){
					EXPECT_EQ(hb_mem_module_open(),0);
					EXPECT_EQ(hb_mem_alloc_com_buf(m_size,m_flag,&com_buf),0);
				}
				if (m_create == 1){
					queue.count = hbmem_num;
					queue.item_size = sizeof(com_buf);
					EXPECT_EQ(hb_mem_create_buf_queue(&queue),0);
					
				}
			}

			void teardown_dequeue(uint32_t m_module,uint32_t m_destroy){
				if (m_destroy == 1){
					hb_mem_destroy_buf_queue(&queue);
				}
				if (m_module == 1){
					// EXPECT_EQ(hb_mem_free_buf(com_buf.fd),0);
					hb_mem_module_close();
				}
			}
		};

		//queue = NULL
		TEST_F(TestHbMemDequeueBuf,hb_mem_dequeue_buf_queue_null){
			MySetUp();
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(com_buf);
			hb_mem_create_buf_queue(&queue);
			EXPECT_EQ(hb_mem_dequeue_buf(NULL,&slot,(void *)&com_buf,timeout),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose();
		}

		//slot = NULL
		TEST_F(TestHbMemDequeueBuf,hb_mem_dequeue_buf_slot_null){
			MySetUp();
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(com_buf);
			hb_mem_create_buf_queue(&queue);
			EXPECT_EQ(hb_mem_dequeue_buf(&queue,NULL,(void *)&com_buf,timeout),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose();
		}

		//buf = NULL
		TEST_F(TestHbMemDequeueBuf,hb_mem_dequeue_buf_buf_null){
			MySetUp();
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(com_buf);
			hb_mem_create_buf_queue(&queue);
			EXPECT_EQ(hb_mem_dequeue_buf(&queue,&slot,NULL,timeout),HB_MEM_ERR_INVALID_PARAMS);
			MyFreeAndClose();
		}

		//timeout = -1
		TEST_F(TestHbMemDequeueBuf,hb_mem_dequeue_buf_timeout__1){
			MySetUp();
			timeout = -1;
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(com_buf);
			hb_mem_create_buf_queue(&queue);
			EXPECT_EQ(hb_mem_dequeue_buf(&queue,&slot,(void *)&com_buf,timeout),0);
			MyFreeAndClose();
		}

		//timeout = 0
		TEST_F(TestHbMemDequeueBuf,hb_mem_dequeue_buf_timeout_0){
			MySetUp();
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(com_buf);
			hb_mem_create_buf_queue(&queue);
			EXPECT_EQ(hb_mem_dequeue_buf(&queue,&slot,(void *)&com_buf,timeout),0);
			MyFreeAndClose();
		}

		//timeout = 100
		TEST_F(TestHbMemDequeueBuf,hb_mem_dequeue_buf__timeout_100){
			MySetUp();
			timeout = 100;
			queue.count = QUEUE_SLOT_CNT;
			queue.item_size = sizeof(com_buf);
			hb_mem_create_buf_queue(&queue);
			EXPECT_EQ(hb_mem_dequeue_buf(&queue,&slot,(void *)&com_buf,timeout),0);
			MyFreeAndClose();
		}

		//flow test
		 //all flow path loop call
		TEST_F(TestHbMemDequeueBuf,hbmem_loop_call){
			for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
				setup_dequeue(1,1);
				EXPECT_EQ(hb_mem_dequeue_buf(&queue,&m_slot,(void *)&com_buf,m_timeout),0);
				teardown_dequeue(1,1);
			}
		}

		//no open
		TEST_F(TestHbMemDequeueBuf,hb_mem_dequeue_buf_no_open){
			EXPECT_EQ(hb_mem_dequeue_buf(&queue,&m_slot,(void *)&com_buf,m_timeout),HB_MEM_ERR_INVALID_PARAMS);
		}

		//no create
		TEST_F(TestHbMemDequeueBuf,hb_mem_dequeue_buf_no_create){
			setup_dequeue(1,0);
			EXPECT_EQ(hb_mem_dequeue_buf(&queue,&m_slot,(void *)&com_buf,m_timeout),HB_MEM_ERR_INVALID_PARAMS);
			teardown_dequeue(1,0);
		}

		//continuous dequeue
		TEST_F(TestHbMemDequeueBuf,hbmem_continuous_dequeue){
			setup_dequeue(1,1);
			for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
				EXPECT_EQ(hb_mem_dequeue_buf(&queue,&m_slot,(void *)&com_buf,m_timeout),0);
			}
			teardown_dequeue(1,1);
		}

		//destroy after dequeue
		TEST_F(TestHbMemDequeueBuf,hbmem_destroy_after_dequeue){
			setup_dequeue(1,1);
			teardown_dequeue(0,1);
			EXPECT_EQ(hb_mem_dequeue_buf(&queue,&m_slot,&com_buf,m_timeout),HB_MEM_ERR_QUEUE_NOT_FOUND);
			teardown_dequeue(1,0);
		}

		//close after dequeue
		TEST_F(TestHbMemDequeueBuf,hbmem_close_after_dequeue){
			setup_dequeue(1,1);
			teardown_dequeue(1,1);
			EXPECT_EQ(hb_mem_dequeue_buf(&queue,&m_slot,&com_buf,m_timeout),HB_MEM_ERR_MODULE_NOT_FOUND);
		}
	}
}