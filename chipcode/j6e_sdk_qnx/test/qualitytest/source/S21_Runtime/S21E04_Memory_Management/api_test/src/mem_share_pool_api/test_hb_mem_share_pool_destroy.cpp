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

namespace test_hb_mem_share_pool_destroy
{
	class TestHbMemSharePoolDestroy: public :: testing::Test
	{
	protected:
		TestHbMemSharePoolDestroy(){
		// You can do set-up work for each test here.
		}
		~TestHbMemSharePoolDestroy(){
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

		void teardown_pool(){
			EXPECT_EQ(hb_mem_module_close(), 0);
		}
           
	};

	//入参fd正常测试，值为有效描述符
	TEST_F(TestHbMemSharePoolDestroy,hb_mem_fd_normal)
	{
		setup_pool(1, 0);
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
		teardown_pool();
	}

	//入参fd异常测试，值为无效描述符，不是create所得
	TEST_F(TestHbMemSharePoolDestroy,hb_mem_fd_no_create_fd)
	{
		setup_pool(1, 0);
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd + hbmem_num),HB_MEM_ERR_POOL_NOT_FOUND);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
		teardown_pool();
	}

	//入参fd异常测试，值为无效描述符，<0
	TEST_F(TestHbMemSharePoolDestroy,hb_mem_fd_lt_0)
	{
		setup_pool(1, 0);
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
		EXPECT_EQ(hb_mem_share_pool_destroy(-1),HB_MEM_ERR_INVALID_PARAMS);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
		teardown_pool();
	}

	//flow test
	//all flow path loop call
	TEST_F(TestHbMemSharePoolDestroy,hbmem_loop_call)
	{
		for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
			setup_pool(1,1);
			EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd,&com_buf),0);
			EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )com_buf.virt_addr),0);
			EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
			teardown_pool();
		}
	}

	//no open
	TEST_F(TestHbMemSharePoolDestroy,hbmem_noopen)
	{
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),HB_MEM_ERR_MODULE_NOT_FOUND);
	}

	//no create
	TEST_F(TestHbMemSharePoolDestroy,hbmem_nocreate)
	{
		setup_pool(1,0);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),HB_MEM_ERR_POOL_NOT_FOUND);
		teardown_pool();
	}

	//continuous destroy
	TEST_F(TestHbMemSharePoolDestroy,hbmem_continuous_destroy)
	{
		setup_pool(1,1);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),HB_MEM_ERR_POOL_NOT_FOUND);
		teardown_pool();
	}

	//no free
	TEST_F(TestHbMemSharePoolDestroy,hbmem_nofree)
	{
		setup_pool(1,1);
		EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd,&com_buf),0);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),HB_MEM_ERR_POOL_BUSY);
		EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )com_buf.virt_addr),0);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
		teardown_pool();
	}

	//close after destroy
	TEST_F(TestHbMemSharePoolDestroy,hbmem_close_after_destroy)
	{
		setup_pool(1,0);
		teardown_pool();
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),HB_MEM_ERR_MODULE_NOT_FOUND);
	}
//-------------------------------------------end--------------------------------//
}