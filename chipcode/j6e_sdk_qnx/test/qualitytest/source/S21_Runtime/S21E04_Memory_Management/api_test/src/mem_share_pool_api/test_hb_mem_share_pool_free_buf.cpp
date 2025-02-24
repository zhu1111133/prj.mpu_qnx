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

namespace test_hb_mem_share_pool_free_buf
{
	class TestHbMemSharePoolFreeBuf: public :: testing::Test
	{
	protected:
		TestHbMemSharePoolFreeBuf(){
		// You can do set-up work for each test here.
		}
		~TestHbMemSharePoolFreeBuf(){
		// You can do clean-up work that doesn't throw exceptions here.
		}

		uint64_t size = 4 * 1024 * 1024;
		int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		hb_mem_share_pool_t pool = {0, };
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

		void teardown_pool(uint32_t m_close,uint32_t m_destroy){
			if (m_destroy == 1){
				EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
			}
			if (m_close == 1){
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}
           
	};

	//入参vaddr正常测试，值为正常alloc分配的地址
	TEST_F(TestHbMemSharePoolFreeBuf, hb_mem_addr_normal)
	{
		setup_pool(1, 0, 0);
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
		EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd,&com_buf),0);
		EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )com_buf.virt_addr),0);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
		teardown_pool(1, 0);
	}

	//入参vaddr异常测试，值为非alloc分配的地址
	TEST_F(TestHbMemSharePoolFreeBuf, hb_mem_addr_no_alloc)
	{
		setup_pool(1, 0, 0);
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
		EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd,&com_buf),0);
		EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )com_buf.virt_addr + size + size),HB_MEM_ERR_INVALID_VADDR);
		EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )com_buf.virt_addr),0);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
		teardown_pool(1, 0);
	}

	//入参vaddr异常测试，值为NULL
	TEST_F(TestHbMemSharePoolFreeBuf, hb_mem_addr_0)
	{
		setup_pool(1, 0, 0);
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
		EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd,&com_buf),0);
		EXPECT_EQ(hb_mem_share_pool_free_buf(0),HB_MEM_ERR_INVALID_PARAMS);
		EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )com_buf.virt_addr),0);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
		teardown_pool(1, 0);
	}

	//入参vaddr异常测试，值为内存池外部alloc的地址
	TEST_F(TestHbMemSharePoolFreeBuf, hb_mem_addr_out_pool)
	{
		setup_pool(1, 0, 0);
		EXPECT_EQ(hb_mem_alloc_com_buf(size,flags,&com_buf),0);
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
		EXPECT_EQ(hb_mem_share_pool_alloc_buf(pool.fd,&com_buf),0);
		EXPECT_EQ(hb_mem_share_pool_free_buf(1),HB_MEM_ERR_INVALID_VADDR);
		EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )com_buf.virt_addr),0);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
		teardown_pool(1, 0);
	}

	//flow test
	//all flow path loop call
	TEST_F(TestHbMemSharePoolFreeBuf, hbmem_loop_call)
	{
		for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
			setup_pool(1,1,1);
			EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr),0);
			teardown_pool(1,1);
		}
	}

	//no open
	TEST_F(TestHbMemSharePoolFreeBuf, hbmem_noopen)
	{
		EXPECT_EQ(hb_mem_share_pool_free_buf(1),HB_MEM_ERR_MODULE_NOT_FOUND);
	}

	//no alloc
	TEST_F(TestHbMemSharePoolFreeBuf, hbmem_noalloc)
	{
		setup_pool(1,1,0);
		EXPECT_EQ(hb_mem_share_pool_free_buf(1), HB_MEM_ERR_INVALID_VADDR);
		teardown_pool(1,1);
	}

	//continuous free
	TEST_F(TestHbMemSharePoolFreeBuf, hbmem_continuous_free)
	{
		setup_pool(1,1,1);
		EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr),0);
		EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )com_buf.virt_addr),HB_MEM_ERR_INVALID_VADDR);
		teardown_pool(1,1);
	}

	//destroy after free
	TEST_F(TestHbMemSharePoolFreeBuf, hbmem_destroy_after_free)
	{
		setup_pool(1,1,0);
		teardown_pool(0,1);
		EXPECT_EQ(hb_mem_share_pool_free_buf(1),HB_MEM_ERR_INVALID_VADDR);
		teardown_pool(1,0);
	}

	//close after free
	TEST_F(TestHbMemSharePoolFreeBuf, hbmem_close_after_free)
	{
		setup_pool(1,1,1);
		EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t)com_buf.virt_addr),0);
		teardown_pool(1,1);
		EXPECT_EQ(hb_mem_share_pool_free_buf((uint64_t )com_buf.virt_addr ),HB_MEM_ERR_MODULE_NOT_FOUND);
	}
//-------------------------------------------end--------------------------------//
}