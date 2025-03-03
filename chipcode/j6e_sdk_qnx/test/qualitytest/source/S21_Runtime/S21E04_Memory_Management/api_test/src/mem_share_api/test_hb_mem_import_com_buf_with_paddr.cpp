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

namespace hbmem_alloc_test{
	namespace test{
		// The fixture for testing class hb_lkof_init.
		class TestHbMemImportWithPa: public :: testing::Test{
		protected:
			TestHbMemImportWithPa(){
			// You can do set-up work for each test here.
			}
			~TestHbMemImportWithPa(){
			// You can do clean-up work that doesn't throw exceptions here.
			}

			int32_t w = 1920, h = 1080; 
			int32_t format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			uint64_t size = 1024 * 1024 * 4; 
			hb_mem_common_buf_t com_buf = {0, };
			hb_mem_common_buf_t out_buf1 = {0, };
			hb_mem_common_buf_t out_buf2 = {0, };

			void setup_alloc(uint32_t m_open,uint32_t m_alloc) {
				if (m_open == 1) {
					EXPECT_EQ(hb_mem_module_open(),0);
				}
				if (m_alloc == 1) {
					EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
				}
			}

			void teardown_alloc(uint32_t m_close,uint32_t m_alloc_free){
				if (m_alloc_free == 1) {
						EXPECT_EQ(hb_mem_free_buf(com_buf.fd),0);
				}
				if (m_close == 1) {
					EXPECT_EQ(hb_mem_module_close(), 0);
				}
			}
		};

	//paramter test
	//入参phys_addr正常测试，值为非NULL
	TEST_F(TestHbMemImportWithPa, normal){
		setup_alloc(1, 1);
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参phys_addr异常测试，值为NULL
	TEST_F(TestHbMemImportWithPa, paddr_0){
		setup_alloc(1, 1);
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(0, size, flags, &out_buf1), HB_MEM_ERR_INVALID_PARAMS);
		teardown_alloc(1, 1);
	}

	//入参phys_addr异常测试，值为非法地址
	TEST_F(TestHbMemImportWithPa, paddr_invalid){
		setup_alloc(1, 1);
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr + 1, size, flags, &out_buf1), HB_MEM_ERR_INVALID_PARAMS);
		teardown_alloc(1, 1);
	}

	//入参size异常测试，值为0
	TEST_F(TestHbMemImportWithPa, size_0){
		setup_alloc(1, 1);
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, 0, flags, &out_buf1), HB_MEM_ERR_INVALID_PARAMS);
		teardown_alloc(1, 1);
	}

	//入参size正常测试，值为-1
	TEST_F(TestHbMemImportWithPa, size__1){
		setup_alloc(1, 1);
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, -1, flags, &out_buf1), HB_MEM_ERR_INVALID_PARAMS);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为随机组合
	TEST_F(TestHbMemImportWithPa, flag_normal){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED;
		flags |= HB_MEM_USAGE_HW_CIM | HB_MEM_USAGE_PRIV_HEAP_DMA;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_CPU_READ_NEVER
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_CPU_READ_NEVER){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_CPU_READ_NEVER;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_CPU_READ_OFTEN
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_CPU_READ_OFTEN){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_CPU_READ_OFTEN;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_CPU_WRITE_NEVER
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_CPU_WRITE_NEVER){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_CPU_WRITE_NEVER;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_CPU_WRITE_OFTEN
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_CPU_WRITE_OFTEN){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_CPU_WRITE_OFTEN;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_HW_CIM
	TEST_F(TestHbMemImportWithPa, flag_nHB_MEM_USAGE_HW_CIM){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_HW_CIM;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_HW_PYRAMID
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_HW_PYRAMID){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_HW_PYRAMID;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_HW_GDC
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_HW_GDC){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_HW_GDC;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_HW_STITCH
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_HW_STITCH){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_HW_STITCH;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_HW_OPTICAL_FLOW
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_HW_OPTICAL_FLOW){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_HW_OPTICAL_FLOW;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_HW_BPU
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_HW_BPU){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_HW_BPU;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_HW_ISP
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_HW_ISP){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_HW_ISP;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_HW_DISPLAY
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_HW_DISPLAY){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_HW_DISPLAY;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_HW_VIDEO_CODEC
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_HW_VIDEO_CODEC){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_HW_VIDEO_CODEC;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_HW_JPEG_CODEC
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_HW_JPEG_CODEC){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_HW_JPEG_CODEC;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_HW_VDSP
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_HW_VDSP){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_HW_VDSP;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_HW_GDC_OUT
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_HW_GDC_OUT){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_HW_GDC_OUT;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_HW_IPC
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_HW_IPC){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_HW_IPC;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_HW_PCIE
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_HW_PCIE){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_HW_PCIE;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_HW_YNR
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_HW_YNR){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_HW_YNR;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_MAP_INITIALIZED
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_MAP_INITIALIZED){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_HW_YNR;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_MAP_UNINITIALIZED
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_MAP_UNINITIALIZED){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_MAP_UNINITIALIZED;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_CACHED
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_CACHED){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_CACHED;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_MEM_POOL
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_MEM_POOL){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_MEM_POOL;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_MEM_SHARE_POOL
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_MEM_SHARE_POOL){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_MEM_SHARE_POOL;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_PRIV_HEAP_DMA
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_PRIV_HEAP_DMA){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_PRIV_HEAP_DMA;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_PRIV_HEAP_RESERVERD
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_PRIV_HEAP_RESERVERD){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_PRIV_HEAP_RESERVERD;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_PRIV_HEAP_RESERVED
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_PRIV_HEAP_RESERVED){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_PRIV_HEAP_RESERVED;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_PRIV_HEAP_SRAM
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_PRIV_HEAP_SRAM){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_PRIV_HEAP_2_RESERVED
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_PRIV_HEAP_2_RESERVED){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag正常测试，值为HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC
	TEST_F(TestHbMemImportWithPa, flag_HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC){
		setup_alloc(1, 1);
		flags = HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC;
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参flag异常测试，值为-1
	TEST_F(TestHbMemImportWithPa, flag__1){
		setup_alloc(1, 1);
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, -1, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//入参buf异常测试，值为NULL
	TEST_F(TestHbMemImportWithPa, buf_null){
		setup_alloc(1, 1);
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, NULL), HB_MEM_ERR_INVALID_PARAMS);
		teardown_alloc(1, 1);
	}

	//flow test
	//流程调用，流程为：不open直接import
	TEST_F(TestHbMemImportWithPa, no_open){
		setup_alloc(0, 0);
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(1, size, flags, &out_buf1), HB_MEM_ERR_MODULE_NOT_FOUND);
		teardown_alloc(0, 0);
	}

	//流程调用，流程为：连续import，再连续free
	TEST_F(TestHbMemImportWithPa, multi_import_multi_free){
		setup_alloc(1, 1);
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf2), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf2.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//流程调用，流程为：连续import和free
	TEST_F(TestHbMemImportWithPa, mluti_import_and_free){
		setup_alloc(1, 1);
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf1.virt_addr), 0);
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf2), 0);
		EXPECT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)out_buf2.virt_addr), 0);
		teardown_alloc(1, 1);
	}

	//流程调用，流程为：close后再import
	TEST_F(TestHbMemImportWithPa, after_close){
		setup_alloc(1, 1);
		teardown_alloc(1, 1);
		EXPECT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &out_buf1), HB_MEM_ERR_MODULE_NOT_FOUND);
	}
    }
}