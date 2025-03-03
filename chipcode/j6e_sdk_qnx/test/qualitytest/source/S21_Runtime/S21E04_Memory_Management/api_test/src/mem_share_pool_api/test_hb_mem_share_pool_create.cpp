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

namespace test_hb_mem_share_pool_create
{
	class TestHbMemSharePoolCreate: public :: testing::Test
	{
	protected:
		TestHbMemSharePoolCreate(){
		// You can do set-up work for each test here.
		}
		~TestHbMemSharePoolCreate(){
		// You can do clean-up work that doesn't throw exceptions here.
		}

		uint64_t size = 4 * 1024 * 1024;
		int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
		hb_mem_share_pool_t pool = {0, };
		int32_t hbmem_num = 10;

		void setup_pool(){
			EXPECT_EQ(hb_mem_module_open(), 0);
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

	//入参num正常测试，值为正常>0
	TEST_F(TestHbMemSharePoolCreate, hb_mem_num_gt_0)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, flags, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参num异常测试，值为=0
	TEST_F(TestHbMemSharePoolCreate, hb_mem_num_eq_0)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(0, size, flags, &pool), HB_MEM_ERR_INVALID_PARAMS);
		teardown_pool(1, 0);
	}

	//入参num异常测试，值为-1
	TEST_F(TestHbMemSharePoolCreate, hb_mem_num_eq_FFFFFFFF)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(0xFFFFFFFF, size, flags, &pool), HB_MEM_ERR_INSUFFICIENT_MEM);
		teardown_pool(1, 0);
	}

	//入参num异常测试，值为整体大小超过了可分配的内存总大小
	TEST_F(TestHbMemSharePoolCreate, hb_mem_num_gt_all)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num * 10000, size, flags, &pool), HB_MEM_ERR_INSUFFICIENT_MEM);
		teardown_pool(1, 0);
	}

	//入参szie正常测试，2M
	TEST_F(TestHbMemSharePoolCreate, hb_mem_size_2M)
	{
		setup_pool();
		size = 2 * 1024 * 1024;
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, flags, &pool),0);
		teardown_pool(1, 1);
	}

	//入参szie正常测试，8M
	TEST_F(TestHbMemSharePoolCreate, hb_mem_size_8M)
	{
		setup_pool();
		size = 8 * 1024 * 1024;
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, flags, &pool),0);
		teardown_pool(1, 1);
	}

	//入参szie异常测试，值为-1
	TEST_F(TestHbMemSharePoolCreate, hb_mem_size__1)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, -1, flags, &pool), HB_MEM_ERR_INSUFFICIENT_MEM);
		teardown_pool(1, 0);
	}

	//入参szie异常测试，值为0
	TEST_F(TestHbMemSharePoolCreate, hb_mem_size_0)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, 0, flags, &pool), HB_MEM_ERR_INVALID_PARAMS);
		teardown_pool(1, 0);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_CPU_READ_NEVER
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_read_never)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_CPU_READ_NEVER, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_CPU_READ_OFTEN
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_read_often)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_CPU_READ_OFTEN, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_CPU_WRITE_OFTEN
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_write_often)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_CPU_WRITE_OFTEN, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_CPU_WRITE_NEVER
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_write_never)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size, HB_MEM_USAGE_CPU_WRITE_NEVER, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_CIM
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_CIM)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_HW_CIM, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_PYRAMID
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_PYRAMID)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_HW_PYRAMID, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_GDC
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_GDC)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_HW_GDC, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_STITCH
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_STITCH)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_HW_STITCH, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_OPTICAL_FLOW
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_OPTICAL_FLOW)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_HW_OPTICAL_FLOW, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_BPU
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_BPU)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_HW_BPU, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_ISP
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_ISP)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_HW_ISP, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_DISPLAY
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_DISPLAY)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_HW_DISPLAY, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_VIDEO_CODEC
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_VIDEO_CODEC)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_HW_VIDEO_CODEC, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_JPEG_CODEC
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_JPEG_CODEC)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_HW_JPEG_CODEC, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_VDSP
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_VDSP)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_HW_VDSP, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_GDC_OUT
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_GDC_OUT)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_HW_GDC_OUT, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_IPC
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_IPC)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_HW_IPC, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_PCIE
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_PCIE)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_HW_PCIE, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_HW_YNR
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_YNR)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_HW_YNR, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_MEM_POOL
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_mem_pool)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_MEM_POOL, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_MEM_SHARE_POOL
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_mem_share_pool)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_MEM_SHARE_POOL, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_DMA
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_mem_heap_dma)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_PRIV_HEAP_DMA, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_RESERVERD
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_mem_heap_reserverd)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_PRIV_HEAP_RESERVERD, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_RESERVED
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_mem_heap_reserved)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_PRIV_HEAP_RESERVED, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_SRAM
	//for J6P
/* 	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_mem_heap_sram)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_PRIV_HEAP_SRAM, &pool), 0);
		teardown_pool(1, 1);
	} */

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_mem_heap_2_reserverd)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_2_RESERVED
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_mem_heap_2_reserved)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_PRIV_HEAP_2_RESERVED, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_mem_heap_sram_limit)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_mem_heap_inline_ecc)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC, &pool), 0);
		teardown_pool(1, 1);
	}

	//for J6P
/* 	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_mem_heap_share)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_PRIV_HEAP_SHARE, &pool), 0);
		EXPECT_EQ(hb_mem_share_pool_destroy(pool.fd),0);
		teardown_pool(0, 1);
	} */

	//入参flags正常测试，值为HB_MEM_USAGE_MAP_INITIALIZED
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_initialized)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_MAP_INITIALIZED, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_MAP_UNINITIALIZED
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_uninitialized)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_MAP_UNINITIALIZED, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_CACHED
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_cached)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_CACHED, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag_contiguous)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags异常测试，值为<0
	TEST_F(TestHbMemSharePoolCreate, hb_mem_flag__1)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, -1, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参flags正常测试，值为随机组合flag，系统不会崩溃
	TEST_F(TestHbMemSharePoolCreate, flags_normal){
		setup_pool();
		flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED;
		flags |= HB_MEM_USAGE_HW_CIM | HB_MEM_USAGE_PRIV_HEAP_DMA;
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, flags, &pool), 0);
		teardown_pool(1, 1);
	}

	//入参pool异常测试，值为NULL
	TEST_F(TestHbMemSharePoolCreate, hb_mem_pool_null)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,HB_MEM_USAGE_HW_MASK,NULL),HB_MEM_ERR_INVALID_PARAMS);
		teardown_pool(1, 0);
	}

	//flow test
	//all flow path loop call
	TEST_F(TestHbMemSharePoolCreate, hbmem_loop_call)
	{
		for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
			setup_pool();
			EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
			teardown_pool(1,1);
		}
	}

	//no open
	TEST_F(TestHbMemSharePoolCreate, hbmem_noopen)
	{
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num, size, flags, &pool), HB_MEM_ERR_MODULE_NOT_FOUND);
	}

	//continuous create
	TEST_F(TestHbMemSharePoolCreate, hbmem_continuous_create)
	{
		hb_mem_share_pool_t m_pool_local[hbmem_num];
		setup_pool();
		for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
			EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&m_pool_local[m_i]),0);
		}
		for (int32_t m_i = 0; m_i < hbmem_num; m_i++){
			EXPECT_EQ(hb_mem_share_pool_destroy(m_pool_local[m_i].fd),0);
		}
		teardown_pool(1, 0);
	}

	//close after create
	TEST_F(TestHbMemSharePoolCreate, hbmem_close_after_create)
	{
		setup_pool();
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),0);
		teardown_pool(1, 1);
		EXPECT_EQ(hb_mem_share_pool_create(hbmem_num,size,flags,&pool),HB_MEM_ERR_MODULE_NOT_FOUND);
	}
//-------------------------------------------end--------------------------------//
}