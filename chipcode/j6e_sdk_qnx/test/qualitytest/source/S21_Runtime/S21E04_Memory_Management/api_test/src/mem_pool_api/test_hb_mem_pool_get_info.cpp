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

namespace hbmem_pool_test
{
	class TestHbMemPoolGetInfo: public :: testing::Test
	{
	protected:
		TestHbMemPoolGetInfo(){
		// You can do set-up work for each test here.
		}
		~TestHbMemPoolGetInfo(){
		// You can do clean-up work that doesn't throw exceptions here.
		}

		uint64_t size = 4 * 1024 * 1024;
		int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		hb_mem_pool_t pool = {0, };
		hb_mem_pool_t pool_get = {0, };
		hb_mem_common_buf_t com_buf = {0, };
		int32_t hbmem_num = 10;

		void check_pool_get_buf()
		{
			EXPECT_EQ(hb_mem_pool_alloc_buf(pool_get.fd,size,&com_buf),0);
			EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)com_buf.virt_addr),0);
		}

		void assert_mem_pool_get_info(hb_mem_pool_t * mem_pool, hb_mem_pool_t * out_mem_pool)
		{
			ASSERT_EQ(mem_pool->flags, out_mem_pool->flags);
			ASSERT_EQ(mem_pool->size, out_mem_pool->size);
			ASSERT_EQ(mem_pool->fd, out_mem_pool->fd);
			ASSERT_EQ(mem_pool->page_size, out_mem_pool->page_size);
			ASSERT_EQ(mem_pool->total_page_cnt, out_mem_pool->total_page_cnt);
			ASSERT_GE(mem_pool->avail_page_cnt, out_mem_pool->avail_page_cnt);
			ASSERT_LE(mem_pool->cur_client_cnt, out_mem_pool->cur_client_cnt);
		}

		void setup_pool(uint32_t m_open,uint32_t m_create,uint32_t m_alloc)
		{
			if (m_open == 1){
				EXPECT_EQ(hb_mem_module_open(), 0);
			}
			if (m_create == 1){
				EXPECT_EQ(hb_mem_pool_create(size,flags,&pool),0);
			}
			if (m_alloc == 1){
				EXPECT_EQ(hb_mem_pool_alloc_buf(pool.fd,size,&com_buf),0);
			}
		}

		void teardown_pool(uint32_t m_close,uint32_t m_free,uint32_t m_destroy)
		{
			if (m_free == 1){
				EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)com_buf.virt_addr),0);
			}
			if (m_destroy == 1){
				EXPECT_EQ(hb_mem_pool_destroy(pool.fd),0);
			}
			if (m_close == 1){
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}
	};


	//入参fd正常测试，值为有效描述符
	TEST_F(TestHbMemPoolGetInfo, normal)
	{

		setup_pool(1, 1, 1);

		EXPECT_EQ(hb_mem_pool_get_info(pool.fd,&pool_get),0);
		assert_mem_pool_get_info(&pool, &pool_get);

		teardown_pool(1, 1, 1);
	}

	//入参fd异常测试，值为无效描述符，没有create所得的fd
	TEST_F(TestHbMemPoolGetInfo, fd_2)
	{

		setup_pool(1, 1, 1);

		EXPECT_EQ(hb_mem_pool_get_info(pool.fd + 1,&pool_get),HB_MEM_ERR_POOL_NOT_FOUND);
		//assert_mem_pool_get_info(&pool, &pool_get);
		//check_pool_get_buf();
		teardown_pool(1, 1, 1);
	}

	//入参fd异常测试，值为无效描述符，<0
	TEST_F(TestHbMemPoolGetInfo, fd_1)
	{

		setup_pool(1, 1, 1);

		EXPECT_EQ(hb_mem_pool_get_info(-1, &pool_get),HB_MEM_ERR_INVALID_PARAMS);
		//assert_mem_pool_get_info(&pool, &pool_get);
		//check_pool_get_buf();
		teardown_pool(1, 1, 1);
	}

	//入参pool异常测试，值为NULL
	TEST_F(TestHbMemPoolGetInfo, buf_null)
	{

		setup_pool(1, 1, 1);

		EXPECT_EQ(hb_mem_pool_get_info(pool.fd,nullptr),HB_MEM_ERR_INVALID_PARAMS);
		//assert_mem_pool_get_info(&pool, &pool_get);
		//check_pool_get_buf();
		teardown_pool(1, 1, 1);
	}

	//flow test
	//all flow path loop call
	TEST_F(TestHbMemPoolGetInfo, hbmem_loop_call)
	{
		for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
			setup_pool(1,1,1);
			EXPECT_EQ(hb_mem_pool_get_info(pool.fd,&pool_get),0);
			assert_mem_pool_get_info(&pool, &pool_get);
			teardown_pool(1,1,1);
		}
	}

	//no open
	TEST_F(TestHbMemPoolGetInfo, hbmem_noopen)
	{
		EXPECT_EQ(hb_mem_pool_get_info(pool.fd,&pool_get),HB_MEM_ERR_MODULE_NOT_FOUND);
	}

	//continuous get pool info
	TEST_F(TestHbMemPoolGetInfo, hbmem_continuous_get)
	{
		setup_pool(1,1,1);
		for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
			EXPECT_EQ(hb_mem_pool_get_info(pool.fd,&pool_get),0);
			assert_mem_pool_get_info(&pool, &pool_get);
		}
		teardown_pool(1,1,1);
	}

	//no alloc
	TEST_F(TestHbMemPoolGetInfo, hbmem_no_alloc)
	{
		setup_pool(1,1,0);
		EXPECT_EQ(hb_mem_pool_get_info(pool.fd,&pool_get),0);
		assert_mem_pool_get_info(&pool, &pool_get);
		teardown_pool(1,0,1);
	}

	//free after get pool info
	TEST_F(TestHbMemPoolGetInfo, hbmem_free_after_get)
	{
		setup_pool(1,1,1);
		teardown_pool(0,1,0);
		EXPECT_EQ(hb_mem_pool_get_info(pool.fd,&pool_get),0);
		assert_mem_pool_get_info(&pool, &pool_get);
		teardown_pool(1,0,1);
	}

	//destroy after get pool info
	TEST_F(TestHbMemPoolGetInfo, hbmem_destroy_after_get)
	{
		setup_pool(1,1,0);
		teardown_pool(0,0,1);
		EXPECT_EQ(hb_mem_pool_get_info(pool.fd,&pool_get),HB_MEM_ERR_POOL_NOT_FOUND);
		teardown_pool(1,0,0);
	}

	//close after get pool info
	TEST_F(TestHbMemPoolGetInfo, hbmem_close_after_get)
	{
		setup_pool(1,1,1);
		teardown_pool(1,1,1);
		EXPECT_EQ(hb_mem_pool_get_info(pool.fd,&pool_get),HB_MEM_ERR_MODULE_NOT_FOUND);
	}
///-------------------------------------------end--------------------------------//
}