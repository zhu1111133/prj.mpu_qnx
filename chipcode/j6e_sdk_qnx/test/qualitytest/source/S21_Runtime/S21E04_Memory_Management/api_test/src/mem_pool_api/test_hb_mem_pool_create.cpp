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
	class TestHbMemPoolCreate: public :: testing::Test
	{
	protected:
		TestHbMemPoolCreate(){
			// You can do set-up work for each test here.
		}
		~TestHbMemPoolCreate(){
			// You can do clean-up work that doesn't throw exceptions here.
		}
		uint64_t size = 4 * 1024 * 1024;
		int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		hb_mem_pool_t  pool = {0, };
		int32_t hbmem_num = 10;

		void setup_pool(){
			EXPECT_EQ(hb_mem_module_open(), 0);
		}

		void teardown_pool(){
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		void assert_mem_pool_info(hb_mem_pool_t * mem_pool, uint64_t size, int64_t flags)
		{
			ASSERT_EQ(mem_pool->flags & (~HB_MEM_USAGE_MEM_POOL), flags & (~HB_MEM_USAGE_MEM_POOL));
			ASSERT_NE(mem_pool->flags & HB_MEM_USAGE_MEM_POOL, 0);
			ASSERT_GT(mem_pool->page_size, 0);
			ASSERT_EQ(mem_pool->size, size & ~(mem_pool->page_size - 1));
			ASSERT_GE(mem_pool->fd, 0);
			if (mem_pool->page_size > 0) {
				ASSERT_EQ(mem_pool->total_page_cnt, (int32_t)mem_pool->size / mem_pool->page_size);
			}
			ASSERT_EQ(mem_pool->avail_page_cnt, mem_pool->total_page_cnt);
			ASSERT_EQ(mem_pool->cur_client_cnt, 0);
		}
	};


	//入参size正常测试，值为正常 2M
	TEST_F(TestHbMemPoolCreate, size_2M)
	{

		setup_pool();
		size = 2 * 1024 * 1024;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool), 0);

		teardown_pool();
	}

	//入参size正常测试，值为正常 8M
	TEST_F(TestHbMemPoolCreate, size_8M)
	{

		setup_pool();
		size = 8 * 1024 * 1024;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool), 0);

		teardown_pool();
	}

	//入参size异常测试，值为=0
	TEST_F(TestHbMemPoolCreate, size_0)
	{

		setup_pool();
		size = 0;
		EXPECT_EQ(hb_mem_pool_create(size,flags,&pool),HB_MEM_ERR_INVALID_PARAMS);

		teardown_pool();
	}

	//入参size异常测试，值为-1
	TEST_F(TestHbMemPoolCreate, size_max)
	{

		setup_pool();
		size = 0xffffffffffffffff;
		EXPECT_EQ(hb_mem_pool_create(size,flags,&pool),HB_MEM_ERR_INSUFFICIENT_MEM);

		teardown_pool();
	}


	//入参flags正常测试，值为HB_MEM_USAGE_CPU_READ_NEVER
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_CPU_READ_NEVER)
	{

		setup_pool();
		flags = HB_MEM_USAGE_CPU_READ_NEVER;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_CPU_READ_OFTEN
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_CPU_READ_OFTEN)
	{

		setup_pool();
		flags = HB_MEM_USAGE_CPU_READ_OFTEN;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_CPU_WRITE_NEVER
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_CPU_WRITE_NEVER)
	{

		setup_pool();
		flags = HB_MEM_USAGE_CPU_WRITE_NEVER;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_CPU_WRITE_OFTEN
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_CPU_WRITE_OFTEN)
	{

		setup_pool();
		flags = HB_MEM_USAGE_CPU_WRITE_OFTEN;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_CIM
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_HW_CIM)
	{

		setup_pool();
		flags = HB_MEM_USAGE_HW_CIM;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_PYRAMID
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_HW_PYRAMID)
	{

		setup_pool();
		flags = HB_MEM_USAGE_HW_PYRAMID;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_GDC
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_HW_GDC)
	{

		setup_pool();
		flags = HB_MEM_USAGE_HW_GDC;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_STITCH
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_HW_STITCH)
	{

		setup_pool();
		flags = HB_MEM_USAGE_HW_STITCH;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_OPTICAL_FLOW
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_HW_OPTICAL_FLOW)
	{

		setup_pool();
		flags = HB_MEM_USAGE_HW_OPTICAL_FLOW;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_BPU
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_HW_BPU)
	{

		setup_pool();
		flags = HB_MEM_USAGE_HW_BPU;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_ISP
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_HW_ISP)
	{

		setup_pool();
		flags = HB_MEM_USAGE_HW_ISP;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_DISPLAY
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_HW_DISPLAY)
	{

		setup_pool();
		flags = HB_MEM_USAGE_HW_DISPLAY;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_VIDEO_CODEC
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_HW_VIDEO_CODEC)
	{

		setup_pool();
		flags = HB_MEM_USAGE_HW_VIDEO_CODEC;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_JPEG_CODEC
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_HW_JPEG_CODEC)
	{

		setup_pool();
		flags = HB_MEM_USAGE_HW_JPEG_CODEC;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_VDSP
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_HW_VDSP)
	{

		setup_pool();
		flags = HB_MEM_USAGE_HW_VDSP;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_GDC_OUT
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_HW_GDC_OUT)
	{

		setup_pool();
		flags = HB_MEM_USAGE_HW_GDC_OUT;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_IPC
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_HW_IPC)
	{

		setup_pool();
		flags = HB_MEM_USAGE_HW_IPC;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_PCIE
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_HW_PCIE)
	{

		setup_pool();
		flags = HB_MEM_USAGE_HW_PCIE;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_YNR
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_HW_YNR)
	{

		setup_pool();
		flags = HB_MEM_USAGE_HW_YNR;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_MEM_POOL
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_MEM_POOL)
	{

		setup_pool();
		flags = HB_MEM_USAGE_MEM_POOL;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_MEM_SHARE_POOL
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_MEM_SHARE_POOL)
	{

		setup_pool();
		flags = HB_MEM_USAGE_MEM_SHARE_POOL;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_DMA
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_PRIV_HEAP_DMA)
	{

		setup_pool();
		flags = HB_MEM_USAGE_PRIV_HEAP_DMA;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_RESERVERD
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_PRIV_HEAP_RESERVERD)
	{

		setup_pool();
		flags = HB_MEM_USAGE_PRIV_HEAP_RESERVERD;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_RESERVED
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_PRIV_HEAP_RESERVED)
	{

		setup_pool();
		flags = HB_MEM_USAGE_PRIV_HEAP_RESERVED;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_SRAM
	//for J6P
/* 	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_PRIV_HEAP_SRAM)
	{

		setup_pool();
		flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	} */

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD)
	{

		setup_pool();
		flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_2_RESERVED
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_PRIV_HEAP_2_RESERVED)
	{

		setup_pool();
		flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT)
	{

		setup_pool();
		flags = HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC)
	{

		setup_pool();
		flags = HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//for J6P
/* 	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_PRIV_HEAP_SHARE)
	{

		setup_pool();
		flags = HB_MEM_USAGE_PRIV_HEAP_SHARE;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	} */

	//入参flags正常测试，值为HB_MEM_USAGE_MAP_INITIALIZED
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_MAP_INITIALIZED)
	{

		setup_pool();
		flags = HB_MEM_USAGE_MAP_INITIALIZED;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}


	//入参flags正常测试，值为HB_MEM_USAGE_MAP_UNINITIALIZED
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_MAP_UNINITIALIZED)
	{

		setup_pool();
		flags = HB_MEM_USAGE_MAP_UNINITIALIZED;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_CACHED
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_CACHED)
	{

		setup_pool();
		flags = HB_MEM_USAGE_CACHED;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF
	TEST_F(TestHbMemPoolCreate, HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF)
	{

		setup_pool();
		flags |= HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags异常测试，值为<0
	TEST_F(TestHbMemPoolCreate, ffffffff)
	{

		setup_pool();
		flags = 0xFFFFFFFFFFFFFFFF;
		EXPECT_EQ(hb_mem_pool_create(size, flags, &pool),0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参flags正常测试，值为随机组合flag，系统不会崩溃
	TEST_F(TestHbMemPoolCreate, flags_normal){
		setup_pool();
		flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED;
		flags |= HB_MEM_USAGE_HW_CIM | HB_MEM_USAGE_PRIV_HEAP_DMA;
		EXPECT_EQ(hb_mem_pool_create(size , flags, &pool), 0);

		assert_mem_pool_info(&pool, size, flags);

		teardown_pool();
	}

	//入参pool异常测试，值为NULL
	TEST_F(TestHbMemPoolCreate, buff_null)
	{

		setup_pool();

		EXPECT_EQ(hb_mem_pool_create(size,flags,nullptr),HB_MEM_ERR_INVALID_PARAMS);

		//EXPECT_EQ(check_pool(size,flags,&pool),0);

		teardown_pool();
	}

	//flow test
	//all flow path loop call
	TEST_F(TestHbMemPoolCreate, hbmem_loop_call)
	{
		for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
			setup_pool();
			EXPECT_EQ(hb_mem_pool_create(size,flags,&pool),0);
			EXPECT_EQ(hb_mem_pool_destroy(pool.fd), 0);
			teardown_pool();
		}
	}

	//no open
	TEST_F(TestHbMemPoolCreate, hbmem_noopen)
	{
		EXPECT_EQ(hb_mem_pool_create(size,flags,&pool),HB_MEM_ERR_MODULE_NOT_FOUND);
	}

	//continuous create
	TEST_F(TestHbMemPoolCreate, hbmem_continuous_create)
	{
		hb_mem_pool_t m_pool_local[hbmem_num];
		setup_pool();
		for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
			EXPECT_EQ(hb_mem_pool_create(size,flags,&m_pool_local[m_i]),0);
		}
		for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
			EXPECT_EQ(hb_mem_pool_destroy(m_pool_local[m_i].fd), 0);
		}
		teardown_pool();
	}

	//close after create
	TEST_F(TestHbMemPoolCreate, hbmem_close_after_create)
	{
		setup_pool();
		teardown_pool();
		EXPECT_EQ(hb_mem_pool_create(size,flags,&pool),HB_MEM_ERR_MODULE_NOT_FOUND);
	}

///-------------------------------------------end--------------------------------//
}