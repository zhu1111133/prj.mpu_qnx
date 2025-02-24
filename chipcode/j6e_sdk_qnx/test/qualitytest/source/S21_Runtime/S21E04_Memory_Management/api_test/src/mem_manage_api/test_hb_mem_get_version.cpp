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
		class TestHbMemGetVersion: public :: testing::Test{
		protected:
			TestHbMemGetVersion(){
			// You can do set-up work for each test here.
			}
			~TestHbMemGetVersion(){
			// You can do clean-up work that doesn't throw exceptions here.
			}

			uint32_t major = 0;
			uint32_t minor = 0;
			uint32_t patch = 0;

			void TestMemGetVersion(uint32_t *major, uint32_t *minor, uint32_t *patch, int32_t expect_ret){
				EXPECT_EQ(hb_mem_get_version(major, minor, patch), -expect_ret);
			}
			
		};

		//parameter test
		//入参major正常测试，值为非NULL
		TEST_F(TestHbMemGetVersion, hbmem_get_version_base_normal){
			test_api_func_case("hbmem_normal");
			TestMemGetVersion(&major, &minor, &patch, 0);
		}

		//入参major正常测试，值为NULL
		TEST_F(TestHbMemGetVersion, hbmem_get_version_base_major_null){
			test_api_func_case("hbmem_normal");
			TestMemGetVersion(NULL, &minor, &patch, -HB_MEM_ERR_INVALID_PARAMS);
		}

		//入参minor正常测试，值为NULL
		TEST_F(TestHbMemGetVersion, hbmem_get_version_base_minor_null){
			test_api_func_case("hbmem_normal");
			TestMemGetVersion(&major, NULL, &patch, -HB_MEM_ERR_INVALID_PARAMS);
		}

		//入参patch正常测试，值为NULL
		TEST_F(TestHbMemGetVersion, hbmem_get_version_base_patch_null){
			test_api_func_case("hbmem_normal");
			TestMemGetVersion(&major, &minor, NULL, -HB_MEM_ERR_INVALID_PARAMS);
		}

		//flow test

	}
}
