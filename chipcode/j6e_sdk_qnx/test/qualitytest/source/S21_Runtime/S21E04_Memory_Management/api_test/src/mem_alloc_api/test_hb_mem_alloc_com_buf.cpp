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
		class TestHbMemAllocComBuf: public :: testing::Test{
			protected:
				TestHbMemAllocComBuf(){
					// You can do set-up work for each test here.
				}
				~TestHbMemAllocComBuf(){
					// You can do clean-up work that doesn't throw exceptions here.
				}
			public:

				uint64_t size = 4UL * 1024UL * 1024UL;
				int64_t flags = HB_MEM_USAGE_CPU_READ_NEVER;
				hb_mem_common_buf_t com_buf = {0, };
				int32_t fd = 0;
				int32_t loop_time = 50;
				int32_t hbmem_num = 0;
				int32_t api_loop_times = 50;

				void TestMemAllocComBuf(uint64_t size, int64_t flags, int32_t expect) {
					int32_t ret = 0;

					EXPECT_EQ(hb_mem_module_open(), 0);
					ret = hb_mem_alloc_com_buf(size, flags, &com_buf);
					EXPECT_EQ(ret, expect);
					if (ret == 0) {
						EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
					}
					EXPECT_EQ(hb_mem_module_close(), 0);
				}

				void setup_alloc() {
					EXPECT_EQ(hb_mem_module_open(), 0);
				}

				void teardown_alloc(uint32_t m_close,uint32_t m_free) {
					if (m_free == 1){
						EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
					}
					if (m_close == 1){
						EXPECT_EQ(hb_mem_module_close(), 0);
					}
				}
		};

		//parameter test
		//入参size正常测试，值为2M （1024 * 1024 * 2）
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_size_2M){
			printf("hbmem_alloc_com_buf_base_size_2M");
			size = 2 * 1024 * 1024;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参size正常测试，值为8M （1024 * 1024 * 8）
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_size_8M){
			printf("hbmem_alloc_com_buf_base_size_8M");
			size = 8 * 1024 * 1024;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参size正常测试，值为6k （1024 * 6）
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_size_6K){
			printf("hbmem_alloc_com_buf_base_size_6K");
			size = 6 * 1024;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参size正常测试，值for循环步进测试，跨度为kernel pagesize大小，循环次数1000次
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_loop_one_buf){
			printf("hbmem_alloc_com_buf_base_loop_one_buf");
			EXPECT_EQ(hb_mem_module_open(), 0);
			size = 64 * 1024; //kernel_page
			for (int i = 0; i < api_loop_times; ++i) {
				EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
				EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
				size += 64 * 1024;
			}
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//入参size异常测试，值为超过内存可用大小
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_size_8G){
			printf("hbmem_alloc_com_buf_base_size_8G\n");
			size = 8UL * 1024UL * 1024UL * 1024UL;
			printf("alloc size is 0x%lx\n", size);
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), HB_MEM_ERR_INSUFFICIENT_MEM);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), HB_MEM_ERR_INVALID_FD);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//入参size异常测试，值为-1
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_size_0xffffffffffffffff){
			printf("hbmem_alloc_com_buf_base_size_0xffffffffffffffff");
			size = 0xffffffffffffffff;
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), HB_MEM_ERR_INSUFFICIENT_MEM);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), HB_MEM_ERR_INVALID_FD);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//入参size异常测试，值为0
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_size_0){
			printf("hbmem_alloc_com_buf_base_size_0");
			size = 0;
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), HB_MEM_ERR_INVALID_FD);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_CPU_READ_NEVER
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_CPU_READ_NEVER){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_CPU_READ_NEVER");
			flags = HB_MEM_USAGE_CPU_READ_NEVER;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_CPU_READ_OFTEN
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_CPU_READ_OFTEN){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_CPU_READ_OFTEN");
			flags = HB_MEM_USAGE_CPU_READ_OFTEN;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_CPU_WRITE_NEVER
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_CPU_WRITE_NEVER){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_CPU_WRITE_NEVER");
			flags = HB_MEM_USAGE_CPU_WRITE_NEVER;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_CPU_WRITE_OFTEN
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_CPU_WRITE_OFTEN){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_CPU_WRITE_OFTEN");
			flags = HB_MEM_USAGE_CPU_WRITE_OFTEN;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_HW_CIM
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_CIM){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_CIM");
			flags = HB_MEM_USAGE_HW_CIM;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_HW_PYRAMID
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_PYRAMID){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_PYRAMID");
			flags = HB_MEM_USAGE_HW_PYRAMID;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_HW_GDC
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_GDC){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_GDC");
			flags = HB_MEM_USAGE_HW_GDC;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_HW_STITCH
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_STITCH){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_STITCH");
			flags = HB_MEM_USAGE_HW_STITCH;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_HW_OPTICAL_FLOW
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_OPTICAL_FLOW){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_OPTICAL_FLOW");
			flags = HB_MEM_USAGE_HW_OPTICAL_FLOW;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_HW_BPU
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_BPU){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_BPU");
			flags = HB_MEM_USAGE_HW_BPU;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_HW_ISP
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_ISP){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_ISP");
			flags = HB_MEM_USAGE_HW_ISP;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_HW_DISPLAY
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_DISPLAY){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_DISPLAY");
			flags = HB_MEM_USAGE_HW_DISPLAY;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_HW_VIDEO_CODEC
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_VIDEO_CODEC){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_VIDEO_CODEC");
			flags = HB_MEM_USAGE_HW_VIDEO_CODEC;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_HW_JPEG_CODEC
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_JPEG_CODEC){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_JPEG_CODECC");
			flags = HB_MEM_USAGE_HW_JPEG_CODEC;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_HW_VDSP
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_VDSP){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_VDSP");
			flags = HB_MEM_USAGE_HW_VDSP;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_HW_GDC_OUT
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_GDC_OUT){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_GDC_OUT");
			flags = HB_MEM_USAGE_HW_GDC_OUT;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_HW_IPC
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_IPC){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_IPC");
			flags = HB_MEM_USAGE_HW_IPC;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_HW_PCIE
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_PCIE){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_PCIE");
			flags = HB_MEM_USAGE_HW_PCIE;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_HW_YNR
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_YNR){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_HW_YNR");
			flags = HB_MEM_USAGE_HW_YNR;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_MEM_POOL
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_MEM_POOL){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_MEM_POOL");
			flags = HB_MEM_USAGE_MEM_POOL;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_MEM_SHARE_POOL
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_MEM_SHARE_POOL){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_MEM_SHARE_POOL");
			flags = HB_MEM_USAGE_MEM_SHARE_POOL;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_DMA
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_PRIV_HEAP_DMA){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_PRIV_HEAP_DMA");
			flags = HB_MEM_USAGE_PRIV_HEAP_DMA;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_RESERVERD
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_PRIV_HEAP_RESERVERD){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_PRIV_HEAP_RESERVERD");
			flags = HB_MEM_USAGE_PRIV_HEAP_RESERVERD;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_RESERVED
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_PRIV_HEAP_RESERVED){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_PRIV_HEAP_RESERVED");
			flags = HB_MEM_USAGE_PRIV_HEAP_RESERVED;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_SRAM
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_PRIV_HEAP_SRAM){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_PRIV_HEAP_SRAM");
			size=1024;
			flags = HB_MEM_USAGE_PRIV_HEAP_SRAM;
			TestMemAllocComBuf(size, flags, 0);
		}  // HB_MEM_USAGE_PRIV_HEAP_SRAM size is small,only 2M

		//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD");
			flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_2_RESERVED
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_PRIV_HEAP_2_RESERVED){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_PRIV_HEAP_2_RESERVED");
			flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT");
			flags = HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC");
			flags = HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC;
			TestMemAllocComBuf(size, flags, 0);
		}

		//for J6P
/* 		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_PRIV_HEAP_SHARE){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_PRIV_HEAP_SHARE");
			flags = HB_MEM_USAGE_PRIV_HEAP_SHARE;
			TestMemAllocComBuf(size, flags, 0);
		} */

		//入参flags正常测试，值为HB_MEM_USAGE_MAP_INITIALIZED
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_MAP_INITIALIZED){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_MAP_INITIALIZED");
			flags = HB_MEM_USAGE_MAP_INITIALIZED;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_MAP_UNINITIALIZED
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_MAP_UNINITIALIZED){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_MAP_UNINITIALIZED");
			flags = HB_MEM_USAGE_MAP_UNINITIALIZED;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_CACHED
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_CACHED){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_CACHED");
			flags = HB_MEM_USAGE_CACHED;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF){
			printf("hbmem_alloc_com_buf_base_flags_HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF");
			flags = HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags异常测试，值为-1
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_flags_0xFFFFFFFFFFFFFFFF){
			printf("hbmem_alloc_com_buf_base_flags_0xFFFFFFFFFFFFFFFF");
			flags = 0xFFFFFFFFFFFFFFFF;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参flags正常测试，值为flags随机组合
		TEST_F(TestHbMemAllocComBuf, flags_normal){
			flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED | HB_MEM_USAGE_MAP_INITIALIZED;
			flags |= HB_MEM_USAGE_HW_CIM | HB_MEM_USAGE_PRIV_HEAP_DMA;
			TestMemAllocComBuf(size, flags, 0);
		}

		//入参buf异常测试，值为NULL
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_com_buf_base_buf_null){
			printf("hbmem_alloc_com_buf_base_buf_null");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, NULL), HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), HB_MEM_ERR_INVALID_FD);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		/*********************************************************************************************************
		****************************************************flow test*********************************************
		**********************************************************************************************************/

		//
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_free) {
			setup_alloc();
			hb_mem_common_buf_t m_com_buf[1000];
			for (int m_i = 0; m_i < hbmem_num; m_i++) {
				ASSERT_EQ(hb_mem_alloc_com_buf(1024, flags, &m_com_buf[m_i]), 0);
			}
			for (int m_i = 0; m_i < hbmem_num; m_i++) {
				ASSERT_EQ(hb_mem_free_buf(m_com_buf[m_i].fd), 0);
			}
			teardown_alloc(1,0);
		}

		//流程调用，调用流程为：open-->alloc -->close 多次调用检查内存泄漏，用大内存分配
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_leak) {
			setup_alloc();
			ASSERT_EQ(hb_mem_alloc_com_buf(size*1000, flags, &com_buf), HB_MEM_ERR_INSUFFICIENT_MEM);
			teardown_alloc(1,0);
			// Check for memory leaks
			// ASSERT_EQ(hb_mem_alloc_leak_check(), 0);
		}

		//流程调用，调用流程为：不open直接alloc 
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_without_open) {
			ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), HB_MEM_ERR_MODULE_NOT_FOUND);
		}

		//流程调用，调用流程为：一直分配，看看系统是否会崩溃，200s
		TEST_F(TestHbMemAllocComBuf, hbmem_while_alloc) {
			int32_t ret = 0;

			setup_alloc();
			while (true) {
				ret = hb_mem_alloc_com_buf(size, flags, &com_buf);
				if (ret < 0)
					break;
			}
			teardown_alloc(1, 0);
		}

		//流程调用，调用流程为：close后alloc
		TEST_F(TestHbMemAllocComBuf, hbmem_alloc_free_multiple) {
			setup_alloc();
			ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			teardown_alloc(1,1);
			ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf),HB_MEM_ERR_MODULE_NOT_FOUND);
		}
	}
}
