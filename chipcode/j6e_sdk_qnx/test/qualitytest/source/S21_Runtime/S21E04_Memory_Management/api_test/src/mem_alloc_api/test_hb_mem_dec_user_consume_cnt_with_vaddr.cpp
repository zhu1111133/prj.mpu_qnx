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
		class TestHbMemDecUserCntVaddr: public :: testing::Test{
		protected:
			TestHbMemDecUserCntVaddr(){
			// You can do set-up work for each test here.
			}
			~TestHbMemDecUserCntVaddr(){
			// You can do clean-up work that doesn't throw exceptions here.
			}
		};

		//parameter test
		//入参vddr正常测试，值为：com_buf.vaddr
		TEST_F(TestHbMemDecUserCntVaddr, normal_com_buf){
			hb_mem_common_buf_t com_buf = {0, };
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			uint64_t size = 1024 * 1024 * 4;

			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), 0);
			ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), 0);
			ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			ASSERT_EQ(hb_mem_module_close(), 0);
		}

		//入参vddr正常测试，值为：graph_buf.vaddr
        TEST_F(TestHbMemDecUserCntVaddr, normal_graph_buf){
			int32_t w = 1920, h = 1080;
			int32_t format = MEM_PIX_FMT_NV12, stride = 0, vstride = 0;
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			hb_mem_graphic_buf_t graph_buf = {0, };

			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_alloc_graph_buf(w, h, format, flags, stride, vstride, &graph_buf), 0);
			ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)graph_buf.virt_addr[0]), 0);
			ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)graph_buf.virt_addr[0]), 0);
			ASSERT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
			ASSERT_EQ(hb_mem_module_close(), 0);
		}

		//入参vddr正常测试，值为：share_pool_buf.vaddr
        TEST_F(TestHbMemDecUserCntVaddr, normal_share_pool_buf){
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			uint64_t size = 1024 * 64;
			int32_t hbmem_num = 10;
			hb_mem_share_pool_t share_pool = {0, };
			hb_mem_common_buf_t com_buf = {0, };

			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_share_pool_create(hbmem_num, size, flags, &share_pool),0);
			ASSERT_EQ(hb_mem_share_pool_alloc_buf(share_pool.fd, &com_buf),0);
			ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), 0);
			ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), 0);
			ASSERT_EQ(hb_mem_share_pool_free_buf((uint64_t )com_buf.virt_addr),0);
			ASSERT_EQ(hb_mem_share_pool_destroy(share_pool.fd),0);
			ASSERT_EQ(hb_mem_module_close(), 0);
		}

		//入参vddr正常测试，值为：非alloc分配buf的vaddr
		TEST_F(TestHbMemDecUserCntVaddr, not_hbmem_paddr){
			hb_mem_common_buf_t com_buf = {0, };
			hb_mem_common_buf_t com_buf2 = {0, };
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			uint64_t size = 1024 * 1024 * 4;

			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			ASSERT_EQ(hb_mem_import_com_buf_with_paddr(com_buf.phys_addr, size, flags, &com_buf2), 0);
			ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)com_buf2.virt_addr), 0);
			ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)com_buf2.virt_addr), 0);
			ASSERT_EQ(hb_mem_free_buf_with_vaddr((uint64_t)com_buf2.virt_addr), 0);
			ASSERT_EQ(hb_mem_module_close(), 0);
		}

		//入参vddr异常测试，值为：vaddr=0
        TEST_F(TestHbMemDecUserCntVaddr, vaddr_eq_0){
			hb_mem_common_buf_t com_buf = {0, };
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			uint64_t size = 1024 * 1024 * 4;

			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), 0);
			ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr(0UL), HB_MEM_ERR_INVALID_PARAMS);
			ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			ASSERT_EQ(hb_mem_module_close(), 0);
		}

		//入参vddr异常测试，值为：vaddr=-1
        TEST_F(TestHbMemDecUserCntVaddr, vaddr_eq_FFFFFFFF){
			hb_mem_common_buf_t com_buf = {0, };
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			uint64_t size = 1024 * 1024 * 4;

			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), 0);
			ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr(-1), HB_MEM_ERR_INVALID_VADDR);
			ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			ASSERT_EQ(hb_mem_module_close(), 0);
		}

		//入参vddr异常测试，值为：pool_buf.vaddr
        TEST_F(TestHbMemDecUserCntVaddr, pool_buf_vaddr){
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			uint64_t pool_size = 1024 * 1024 * 4, size = 1024 * 64;
			hb_mem_common_buf_t com_buf = {0, };
			hb_mem_common_buf_t com_buf2 = {0, };
			hb_mem_pool_t pool = {0, };

			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_pool_create(pool_size, flags, &pool),0);
			ASSERT_EQ(hb_mem_pool_alloc_buf(pool.fd, size, &com_buf),0);
			ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf2), 0);
			ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)com_buf2.virt_addr), 0);

			ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), HB_MEM_ERR_INVALID_VADDR);
	
			ASSERT_EQ(hb_mem_free_buf(com_buf2.fd), 0);
			ASSERT_EQ(hb_mem_pool_free_buf((uint64_t )com_buf.virt_addr),0);
			ASSERT_EQ(hb_mem_pool_destroy(pool.fd),0);
			ASSERT_EQ(hb_mem_module_close(), 0);
		}

		//入参vddr异常测试，值为：graph_group_buf.vaddr
        TEST_F(TestHbMemDecUserCntVaddr, graph_group_buf_vaddr){
			int32_t w[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
			int32_t h[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
			int32_t format[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
			int32_t stride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
			int32_t vstride[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
			int64_t flags[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
			hb_mem_graphic_buf_group_t graph_buf_group = {0, };
			uint32_t bitmap = 0xFF;
			int32_t i = 0;
			uint64_t size = 1024 * 64;
			hb_mem_common_buf_t com_buf = {0, };

			ASSERT_EQ(hb_mem_module_open(), 0);
			for (i = 0; i < HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
				if (bitmap & (1u << i)) {
					w[i] = 1920;
					h[i] = 1080;
					format[i] = MEM_PIX_FMT_NV12;
					flags[i] = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
					stride[i] = 0;
					vstride[i] = 0;
				}
			}
			ASSERT_EQ(hb_mem_alloc_graph_buf_group(w, h, format, flags, stride, vstride, &graph_buf_group, bitmap), 0);
			ASSERT_EQ(hb_mem_alloc_com_buf(size, flags[0], &com_buf), 0);
			ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), 0);
			ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)graph_buf_group.graph_group[0].virt_addr[0]), HB_MEM_ERR_INVALID_VADDR);
			ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			ASSERT_EQ(hb_mem_free_buf(graph_buf_group.graph_group[0].fd[0]), 0);
			ASSERT_EQ(hb_mem_module_close(), 0);
		}

		//流程调用，流程为：open前调用dec
        TEST_F(TestHbMemDecUserCntVaddr, dec_before_open){
			hb_mem_common_buf_t com_buf = {0, };

			ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr + 1UL), HB_MEM_ERR_MODULE_NOT_FOUND);
		}

        //流程调用，流程为：alloc前调用dec
        TEST_F(TestHbMemDecUserCntVaddr, dec_before_alloc){
			hb_mem_common_buf_t com_buf = {0, };

			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr + 1UL), HB_MEM_ERR_INVALID_VADDR);
			ASSERT_EQ(hb_mem_module_close(), 0);
		}

        //流程调用，流程为：alloc后调用dec
        TEST_F(TestHbMemDecUserCntVaddr, dec_after_alloc){
			hb_mem_common_buf_t com_buf = {0, };
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			uint64_t size = 1024 * 1024 * 4;

			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), 0);
			ASSERT_EQ(hb_mem_module_close(), 0);
		}

        //流程调用，流程为：inc后多次调用dec
        TEST_F(TestHbMemDecUserCntVaddr, double_dec_after_inc){
			hb_mem_common_buf_t com_buf = {0, };
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			uint64_t size = 1024 * 1024 * 4;

			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			ASSERT_EQ(hb_mem_inc_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), 0);
			ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), 0);
			ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), 0);
			ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), HB_MEM_ERR_INVALID_VADDR);
			ASSERT_EQ(hb_mem_module_close(), 0);
		}

        //流程调用，流程为：free后调用dec
        TEST_F(TestHbMemDecUserCntVaddr, dec_after_free){
			hb_mem_common_buf_t com_buf = {0, };
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			uint64_t size = 1024 * 1024 * 4;

			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), HB_MEM_ERR_INVALID_VADDR);
			ASSERT_EQ(hb_mem_module_close(), 0);
		}

        //流程调用，流程为：close后调用dec
        TEST_F(TestHbMemDecUserCntVaddr, dec_after_close){
			hb_mem_common_buf_t com_buf = {0, };
			int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
			uint64_t size = 1024 * 1024 * 4;

			ASSERT_EQ(hb_mem_module_open(), 0);
			ASSERT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			ASSERT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			ASSERT_EQ(hb_mem_module_close(), 0);
			ASSERT_EQ(hb_mem_dec_user_consume_cnt_with_vaddr((uint64_t)com_buf.virt_addr), HB_MEM_ERR_MODULE_NOT_FOUND);
		}
		

	}
}