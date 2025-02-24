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

namespace test_hb_mem_share_pool_get_info
{
	class TestTestHbMemSharePoolGetInfo: public :: testing::Test
	{
	protected:
		TestTestHbMemSharePoolGetInfo(){
		// You can do set-up work for each test here.
		}
		~TestTestHbMemSharePoolGetInfo(){
		// You can do clean-up work that doesn't throw exceptions here.
		}
		uint64_t size = 4 * 1024 * 1024;
		int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		hb_mem_share_pool_t pool = {0, };
		hb_mem_share_pool_t pool_get_info = {0, };
		hb_mem_common_buf_t com_buf = {0, };
		int32_t hbmem_num = 10;

		void setup_pool(uint32_t m_open,uint32_t m_create,uint32_t m_alloc){
			if (m_open == 1){
				EXPECT_EQ(hb_mem_module_open(), 0);
			}
			if (m_create == 1){
				EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
			}
			if (m_alloc == 1){
				EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd,&com_buf),0);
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

		void assert_mem_share_pool_info(hb_mem_share_pool_t * mem_pool)
		{
			//ASSERT_EQ(mem_pool->flags, flags);
			ASSERT_EQ(mem_pool->size, size);
			ASSERT_GE(mem_pool->fd, 0);
			ASSERT_EQ(mem_pool->total_buf_cnt, hbmem_num);
			ASSERT_EQ(mem_pool->avail_buf_cnt, hbmem_num);
		}
	};

	//入参fd正常测试，值为有效描述符
	TEST_F(TestTestHbMemSharePoolGetInfo, hb_mem_fd_normal)
	{
		setup_pool(1, 0, 0);
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
		EXPECT_EQ(hb_mem_share_pool_get_info(pool.fd,&pool_get_info),0);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
		teardown_pool(1, 0, 0);
	}

	//入参fd异常测试，值为无效描述符，不是create所得的fd
	TEST_F(TestTestHbMemSharePoolGetInfo, hb_mem_fd_canot_create)
	{
		setup_pool(1, 0, 0);
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
		EXPECT_EQ(hb_mem_share_pool_get_info(pool.fd + hbmem_num,&pool_get_info),HB_MEM_ERR_POOL_NOT_FOUND);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
		teardown_pool(1, 0, 0);
	}

	//
	TEST_F(TestTestHbMemSharePoolGetInfo, hb_mem_fd_0)
	{
		setup_pool(1, 0, 0);
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
		EXPECT_EQ(hb_mem_share_pool_get_info(0,&pool_get_info),HB_MEM_ERR_POOL_NOT_FOUND);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
		teardown_pool(1, 0, 0);
	}

	//入参fd异常测试，值为无效描述符，<0
	TEST_F(TestTestHbMemSharePoolGetInfo, hb_mem_fd__1)
	{
		setup_pool(1, 0, 0);
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
		EXPECT_EQ(hb_mem_share_pool_get_info(-1, &pool_get_info), HB_MEM_ERR_INVALID_PARAMS);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
		teardown_pool(1, 0, 0);
	}

	//入参pool异常测试，值为NULL
	TEST_F(TestTestHbMemSharePoolGetInfo, hb_mem_null)
	{
		setup_pool(1, 0, 0);
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
		EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd,&com_buf),0);
		EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )com_buf.virt_addr),0);
		EXPECT_EQ(hb_mem_share_pool_get_info(pool.fd,NULL),HB_MEM_ERR_INVALID_PARAMS);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
		teardown_pool(1, 0, 0);
	}

	//flow test
	//all flow path loop call
	TEST_F(TestTestHbMemSharePoolGetInfo, hbmem_loop_call)
	{
		for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
			setup_pool(1,1,0);
			EXPECT_EQ(hb_mem_share_pool_get_info(pool.fd, &pool_get_info), 0);
			assert_mem_share_pool_info(&pool_get_info);
			teardown_pool(1, 0, 1);
		}
	}

	//no open
	TEST_F(TestTestHbMemSharePoolGetInfo, hbmem_noopen)
	{
		EXPECT_EQ(hb_mem_share_pool_get_info(pool.fd,&pool_get_info),HB_MEM_ERR_MODULE_NOT_FOUND);
	}

	//no alloc
	TEST_F(TestTestHbMemSharePoolGetInfo, hbmem_noalloc)
	{
		setup_pool(1,1,0);
		EXPECT_EQ(hb_mem_share_pool_get_info(pool.fd,&pool_get_info),0);
		assert_mem_share_pool_info(&pool_get_info);
		teardown_pool(1,0,1);
	}

	//continuous get share pool info
	TEST_F(TestTestHbMemSharePoolGetInfo, hbmem_continuous_get)
	{
		setup_pool(1,1,0);
		for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
			EXPECT_EQ(hb_mem_share_pool_get_info(pool.fd,&pool_get_info),0);
			assert_mem_share_pool_info(&pool_get_info);
		}
		teardown_pool(1,0,1);
	}

	//free after get share pool info
	TEST_F(TestTestHbMemSharePoolGetInfo, hbmem_free_after_get)
	{
		setup_pool(1,1,1);
		teardown_pool(0,1,0);
		EXPECT_EQ(hb_mem_share_pool_get_info(pool.fd,&pool_get_info),0);
		assert_mem_share_pool_info(&pool_get_info);
		teardown_pool(1,0,1);
	}

	//destroy after get share pool info
	TEST_F(TestTestHbMemSharePoolGetInfo, hbmem_destroy_after_get)
	{
		setup_pool(1,1,1);
		teardown_pool(0,1,1);
		EXPECT_EQ(hb_mem_share_pool_get_info(pool.fd,&pool_get_info),HB_MEM_ERR_POOL_NOT_FOUND);
		teardown_pool(1,0,0);
	}

	//close after get share pool info
	TEST_F(TestTestHbMemSharePoolGetInfo, hbmem_close_after_get)
	{
		setup_pool(1,1,1);
		teardown_pool(1,1,1);
		EXPECT_EQ(hb_mem_share_pool_get_info(pool.fd,&pool_get_info),HB_MEM_ERR_MODULE_NOT_FOUND);
	}
//-------------------------------------------end--------------------------------//
}