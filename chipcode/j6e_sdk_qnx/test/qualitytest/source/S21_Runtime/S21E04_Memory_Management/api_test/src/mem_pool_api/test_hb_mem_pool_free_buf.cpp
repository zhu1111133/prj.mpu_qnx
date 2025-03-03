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
	class TestHbMemPoolFreeBuf: public :: testing::Test
	{
	protected:
		TestHbMemPoolFreeBuf(){
		// You can do set-up work for each test here.
		}
		~TestHbMemPoolFreeBuf(){
		// You can do clean-up work that doesn't throw exceptions here.
		}

		uint64_t size = 4 * 1024 * 1024;
		int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		hb_mem_pool_t pool = {0, };
		hb_mem_common_buf_t com_buf = {0, };
		int32_t hbmem_num = 10;

		void setup_pool(uint32_t m_open,uint32_t m_create,uint32_t m_alloc){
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

		void teardown_pool(uint32_t m_close,uint32_t m_destroy, uint32_t m_free){
			if (m_free == 1) {
				EXPECT_EQ(hb_mem_pool_free_buf((uint64_t )com_buf.virt_addr), 0);
			}
			if (m_destroy == 1){
				EXPECT_EQ(hb_mem_pool_destroy(pool.fd), 0);
			}
			if (m_close == 1){
				EXPECT_EQ(hb_mem_module_close(), 0);
			}
		}
	};


	//入参vaddr正常调用，值为alloc分配的地址
	TEST_F(TestHbMemPoolFreeBuf, normal)
	{

		setup_pool(1, 1, 0);

		EXPECT_EQ(hb_mem_pool_alloc_buf(pool.fd,size,&com_buf),0);

		teardown_pool(1, 1, 1);
	}


	//入参vaddr异常调用，值为不是alloc分配的地址
	TEST_F(TestHbMemPoolFreeBuf, addr_invalid)
	{
		setup_pool(1, 1, 0);
		EXPECT_EQ(hb_mem_pool_alloc_buf(pool.fd,size,&com_buf),0);
		EXPECT_EQ(hb_mem_pool_free_buf(-1), HB_MEM_ERR_INVALID_VADDR);

		teardown_pool(1, 1, 1);
	}

	//入参vaddr异常调用，值为内存池外部alloc的地址
	TEST_F(TestHbMemPoolFreeBuf, addr_1)
	{
		setup_pool(1, 1, 0);
		EXPECT_EQ(hb_mem_pool_alloc_buf(pool.fd,size,&com_buf),0);
		EXPECT_EQ(hb_mem_pool_free_buf((uint64_t )com_buf.virt_addr + size + 1),HB_MEM_ERR_INVALID_VADDR);

		teardown_pool(1, 1, 1);
	}

	//入参vaddr异常调用，值为NULL
	TEST_F(TestHbMemPoolFreeBuf, addr_2)
	{

		setup_pool(1, 1, 0);

		EXPECT_EQ(hb_mem_pool_alloc_buf(pool.fd,size,&com_buf),0);
		EXPECT_EQ(hb_mem_pool_free_buf(0),HB_MEM_ERR_INVALID_PARAMS);

		teardown_pool(1, 1, 1);
	}

	//入参vaddr正常调用，值为vaddr + offest
	TEST_F(TestHbMemPoolFreeBuf, addr_3)
	{
		setup_pool(1, 1, 0);

		EXPECT_EQ(hb_mem_pool_alloc_buf(pool.fd,size,&com_buf),0);
		EXPECT_EQ(hb_mem_pool_free_buf((uint64_t )com_buf.virt_addr + 1),0);

		teardown_pool(1, 1, 0);
	}

	//flow test
	//all flow path loop call
	TEST_F(TestHbMemPoolFreeBuf, hbmem_loop_call)
	{
		for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
			setup_pool(1, 1, 1);
			EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)com_buf.virt_addr),0);
			teardown_pool(1, 1, 0);
		}
	}

	//no open
	TEST_F(TestHbMemPoolFreeBuf, hbmem_noopen)
	{
		EXPECT_EQ(hb_mem_pool_free_buf(1),HB_MEM_ERR_MODULE_NOT_FOUND);
	}

	//no alloc
	TEST_F(TestHbMemPoolFreeBuf, hbmem_noalloc)
	{
		setup_pool(1,1,0);
		EXPECT_EQ(hb_mem_pool_free_buf(1),HB_MEM_ERR_INVALID_VADDR);
		teardown_pool(1,1, 0);
	}

	//continuous free
	TEST_F(TestHbMemPoolFreeBuf, hbmem_continuous_free)
	{
		hb_mem_common_buf_t m_com_buf_local[hbmem_num];
		setup_pool(1,1,0);
		for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
			EXPECT_EQ(hb_mem_pool_alloc_buf(pool.fd, 1024 * 50, &m_com_buf_local[m_i]), 0);
		}
		for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
			EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)m_com_buf_local[m_i].virt_addr),0);
		}
		teardown_pool(1,1, 0);
	}

	//destroy after free
	TEST_F(TestHbMemPoolFreeBuf, hbmem_destroy_after_free)
	{
		setup_pool(1,1,1);
		EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)com_buf.virt_addr),0);
		teardown_pool(0,1, 0);
		EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)com_buf.virt_addr),HB_MEM_ERR_INVALID_VADDR);
		teardown_pool(1,0, 0);
	}

	//close after free
	TEST_F(TestHbMemPoolFreeBuf, hbmem_close_after_free)
	{
		setup_pool(1,1,1);
		teardown_pool(1, 0, 0);
		EXPECT_EQ(hb_mem_pool_free_buf((uint64_t)com_buf.virt_addr),HB_MEM_ERR_MODULE_NOT_FOUND);
	}
///-------------------------------------------end--------------------------------//
}