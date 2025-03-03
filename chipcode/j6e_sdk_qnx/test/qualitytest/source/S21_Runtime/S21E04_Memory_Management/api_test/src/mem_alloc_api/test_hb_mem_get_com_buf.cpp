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
		class TestHbMemGetComBuf: public :: testing::Test{
		protected:
			TestHbMemGetComBuf(){
			// You can do set-up work for each test here.
			}
			~TestHbMemGetComBuf(){
			// You can do clean-up work that doesn't throw exceptions here.
			}

			uint64_t size = 4 * 1024 * 1024;
			int64_t flag = HB_MEM_USAGE_CPU_READ_OFTEN;
			hb_mem_common_buf_t com_buf = {0, };
			hb_mem_common_buf_t info = {0, };
			int32_t fd = 0;
			int32_t share_id = 0;
			int64_t flags = 0;
			uint64_t virt_addr = 0;
			uint8_t *phys_addr = NULL;
			uint64_t offset = 0;
			int32_t hbmem_num = 10;

			void compare_get_common_buf(hb_mem_common_buf_t *in_buf, hb_mem_common_buf_t *out_buf)
			{
				EXPECT_EQ(in_buf->fd, out_buf->fd); // It may be same in differe process
				EXPECT_EQ(in_buf->share_id, out_buf->share_id);
				EXPECT_EQ(in_buf->flags, out_buf->flags);
				EXPECT_EQ(in_buf->size, out_buf->size);
				EXPECT_EQ(in_buf->virt_addr, out_buf->virt_addr); // It may be same in differe process
				EXPECT_EQ(in_buf->phys_addr, out_buf->phys_addr);
			}

			void setup_alloc(uint32_t m_open,uint32_t m_alloc) {
				if (m_open == 1){
					EXPECT_EQ(hb_mem_module_open(), 0);
				}
				if (m_alloc == 1){
					EXPECT_EQ(hb_mem_alloc_com_buf(size, flag, &com_buf), 0);
				}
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
		//入参fd正常测试，值为有效描述符，检测get信息是否匹配
		TEST_F(TestHbMemGetComBuf, hbmem_get_com_buf_normal){
			printf("hbmem_get_com_buf_normal");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
			compare_get_common_buf(&com_buf, &info);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//入参fd异常测试，值为无效描述符，不是alloc所得的buf.fd
		TEST_F(TestHbMemGetComBuf, hbmem_get_com_buf_fd_inval){
			printf("hbmem_get_com_buf_fd_inval");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd + 100, &com_buf), HB_MEM_ERR_INVALID_FD);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//入参fd异常测试，值为无效描述符，-1
		TEST_F(TestHbMemGetComBuf, hbmem_get_com_buf_fd__1){
			printf("hbmem_get_com_buf_fd__1");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_get_com_buf(-1, &com_buf), HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//入参buf异常测试，值为NULL
		TEST_F(TestHbMemGetComBuf, hbmem_get_com_buf_buf_null){
			printf("hbmem_get_com_buf_buf_null");
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_alloc_com_buf(size, flags, &com_buf), 0);
			EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, NULL), HB_MEM_ERR_INVALID_PARAMS);
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//flow test
		//流程调用，流程为：不open,直接get
		TEST_F(TestHbMemGetComBuf, hbmem_noopen_get) {
			EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), HB_MEM_ERR_MODULE_NOT_FOUND);
		}

		//
		TEST_F(TestHbMemGetComBuf, hbmem_loop_get_mem) {
			for (int m_i = 0; m_i < hbmem_num; m_i++) {
				setup_alloc(1,1);
				EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);  
				compare_get_common_buf(&com_buf, &info);   
				teardown_alloc(1,1);
			}
		}          
		

		//流程调用，流程为：不alloc 直接get
		TEST_F(TestHbMemGetComBuf, hbmem_noalloc_get) {
			setup_alloc(1,0);
			EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), HB_MEM_ERR_INVALID_FD);  
			teardown_alloc(1,0);
		}

		//流程调用，流程为：连续get多次，每次都对比get信息
		TEST_F(TestHbMemGetComBuf, hbmem_get_count) {
			setup_alloc(1,1);
			for (int m_i = 0; m_i < hbmem_num; m_i++) {
				EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), 0);
				compare_get_common_buf(&com_buf, &info); 
			}
			teardown_alloc(1,1);
		}

		//流程调用，流程为：free后get
		TEST_F(TestHbMemGetComBuf, hbmem_free_get) {
			setup_alloc(1,1);
			teardown_alloc(0,1);
			EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), HB_MEM_ERR_INVALID_FD); 
			teardown_alloc(1,0);
		}

		//流程调用，流程为：close后get
		TEST_F(TestHbMemGetComBuf, hbmem_close_get) {
			setup_alloc(1,1);
			teardown_alloc(1,1);
			EXPECT_EQ(hb_mem_get_com_buf(com_buf.fd, &info), HB_MEM_ERR_MODULE_NOT_FOUND); 
		}

	}
}