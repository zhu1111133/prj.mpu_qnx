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

namespace test_hb_mem_share_pool_alloc_buf
{
	class TestHbMemSharePoolAllocBuf: public :: testing::Test
	{
	protected:
		TestHbMemSharePoolAllocBuf(){
		// You can do set-up work for each test here.
		}
		~TestHbMemSharePoolAllocBuf(){
		// You can do clean-up work that doesn't throw exceptions here.
		}

		uint64_t size = 4 * 1024 * 1024;
		int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		hb_mem_share_pool_t pool = {0, };
		hb_mem_common_buf_t com_buf = {0, };
		int32_t hbmem_num = 10;

		void setup_pool(uint32_t m_open,uint32_t m_create){
			if (m_open == 1){
				EXPECT_EQ(hb_mem_module_open(), 0);
			}
			if (m_create == 1){
				EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
			}
		}		

		void teardown_pool(uint32_t m_close,uint32_t m_free,uint32_t m_destroy){
			if (m_free == 1){
				EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )com_buf.virt_addr),0);
			}
			if (m_destroy == 1){
				EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
			}
			if (m_close == 1){
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}
           
	};


	//入参fd正常参数，值为有效描述符
	TEST_F(TestHbMemSharePoolAllocBuf, hb_mem_fd_normal)
	{
		setup_pool(1, 0);
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
		EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd,&com_buf),0);
		EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )com_buf.virt_addr),0);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
		teardown_pool(1, 0, 0);
	}

	//入参fd异常参数，值为无效描述符，不是create所得
	TEST_F(TestHbMemSharePoolAllocBuf, hb_mem_no_create_fd)
	{
		setup_pool(1, 0);
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
		EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd + hbmem_num,&com_buf),HB_MEM_ERR_POOL_NOT_FOUND);
		// EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )com_buf.virt_addr),0);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
		teardown_pool(1, 0, 0);
	}

	//入参fd异常参数，值为无效描述符，<0
	TEST_F(TestHbMemSharePoolAllocBuf, hb_mem_fd__1)
	{
		setup_pool(1, 0);
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
		EXPECT_EQ(hb_mem_share_pool_alloc_buf(-1,&com_buf),HB_MEM_ERR_INVALID_PARAMS);
		// EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )com_buf.virt_addr),0);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
		teardown_pool(1, 0, 0);
	}

	//入参buf异常参数，值为NULL
	TEST_F(TestHbMemSharePoolAllocBuf, hb_mem_buf_null)
	{
		setup_pool(1, 0);
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
		EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd,NULL),HB_MEM_ERR_INVALID_PARAMS);
		// EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )com_buf.virt_addr),0);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
		teardown_pool(1, 0, 0);
	}

	//
	TEST_F(TestHbMemSharePoolAllocBuf, hb_mem_alloc_normal)
	{
		for (int i = 0; i < hbmem_num; i++)
		{
			setup_pool(1, 0);
			EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
			EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd,&com_buf),0);
			EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )com_buf.virt_addr),0);
			EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
			teardown_pool(1, 0, 0);
		}
	}

	//flow test
	//all flow path loop call
	TEST_F(TestHbMemSharePoolAllocBuf, hbmem_loop_call)
	{
		for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
			setup_pool(1,1);
			EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd,&com_buf),0);
			teardown_pool(1,1,1);
		}
	}

	//continuous alloc
	TEST_F(TestHbMemSharePoolAllocBuf, hbmem_continuous_allocation_release)
	{
		hb_mem_common_buf_t m_con_com_buf[hbmem_num];
		setup_pool(1,1);
		for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
			EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd,&m_con_com_buf[m_i]),0);
		}
		for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
			EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)m_con_com_buf[m_i].virt_addr),0);
		}
		teardown_pool(1,0,1);
	}

	//no open
	TEST_F(TestHbMemSharePoolAllocBuf, hbmem_noopen)
	{
		EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd,&com_buf),HB_MEM_ERR_MODULE_NOT_FOUND);
	}

	//no create
	TEST_F(TestHbMemSharePoolAllocBuf, hbmem_nocreate)
	{
		setup_pool(1,0);
		EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd,&com_buf),HB_MEM_ERR_POOL_NOT_FOUND);
		teardown_pool(1,0,0);
	}

	//destroy after alloc
	TEST_F(TestHbMemSharePoolAllocBuf, hbmem_destroy_after_alloc)
	{
		setup_pool(1,1);
		teardown_pool(0,0,1);
		EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd,&com_buf),HB_MEM_ERR_POOL_NOT_FOUND);	
		teardown_pool(1,0,0);
	}

	//while alloc 200s
	TEST_F(TestHbMemSharePoolAllocBuf, while_alloc)
	{
		setup_pool(1,1);
		struct timeval m_tv1;
		struct timeval m_tv2;
		gettimeofday(&m_tv1, NULL);
		printf("second: %ld\n", m_tv1.tv_sec);
		while(1){
			EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd,&com_buf),0);
			EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr),0);
			usleep(10);
			gettimeofday(&m_tv2, NULL);
			if ((m_tv2.tv_sec - m_tv1.tv_sec) > 1){
				break;
			}
		}
		teardown_pool(1, 0, 1);
	}

	//close after alloc
	TEST_F(TestHbMemSharePoolAllocBuf, hbmem_close_after_alloc)
	{
		setup_pool(1,1);
		teardown_pool(1,0,1);
		EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd,&com_buf),HB_MEM_ERR_MODULE_NOT_FOUND);	
	}
//-------------------------------------------end--------------------------------//
}