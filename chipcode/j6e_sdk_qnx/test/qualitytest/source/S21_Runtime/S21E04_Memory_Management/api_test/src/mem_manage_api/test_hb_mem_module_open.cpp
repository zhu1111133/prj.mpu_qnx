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
		class TestHbMemModuleOpen: public :: testing::Test{
			protected:
				TestHbMemModuleOpen(){
				// You can do set-up work for each test here.
				}
				~TestHbMemModuleOpen(){
				// You can do clean-up work that doesn't throw exceptions here.
				}

		};
		//parameter test

		//flow test
		//流程调用，正常流程调用
		TEST_F(TestHbMemModuleOpen, test_hb_mem_module_open) {
			EXPECT_EQ(hb_mem_module_open(), 0);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

		//流程调用，异常流程调用，打开后不关闭，持续200s
		TEST_F(TestHbMemModuleOpen, test_hb_mem_module_open_with_delay) {
			EXPECT_EQ(hb_mem_module_open(), 0);
			sleep(2);
			EXPECT_EQ(hb_mem_module_close(), 0);
		}

	}
}