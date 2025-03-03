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

namespace hbmem_manage_test{
	namespace test{
		// The fixture for testing class hb_lkof_init.
		class TestHbMemModuleClose: public :: testing::Test{
		protected:
			TestHbMemModuleClose(){
			// You can do set-up work for each test here.
			}
			~TestHbMemModuleClose(){
			// You can do clean-up work that doesn't throw exceptions here.
			}
		};

		//flow test
		//流程调用，异常流程调用，不open，直接close
		TEST_F(TestHbMemModuleClose, test_hb_mem_module_close) {
			EXPECT_EQ(hb_mem_module_close(), HB_MEM_ERR_MODULE_NOT_FOUND);
		}

		//流程调用，异常流程调用，open一次，close多次
		TEST_F(TestHbMemModuleClose, test_hb_mem_module_open_close) {
			EXPECT_EQ(hb_mem_module_open(), 0);
			for (int m_i = 0; m_i < 3; m_i++) {
				if (m_i ==0 ){
					EXPECT_EQ(hb_mem_module_close(), 0);
				}
				else{
					EXPECT_EQ(hb_mem_module_close(), HB_MEM_ERR_MODULE_NOT_FOUND);
				}
			}
		}
	}
}
