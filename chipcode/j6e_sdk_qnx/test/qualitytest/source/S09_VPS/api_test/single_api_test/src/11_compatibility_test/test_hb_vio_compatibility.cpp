#include "gtest/gtest.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "vio_api_test.h"
#include "vio_api_utilities.h"
#include "vio_test_utilities.h"

namespace vps
{
namespace vpm
{
namespace
{
class test_hb_vio_compatibility : public ::testing::Test {
    protected:
	test_hb_vio_compatibility()
	{
		// You can do set-up work for each test here.
	}
	~test_hb_vio_compatibility()
	{
		// You can do clean-up work that doesn't throw exceptions here.
	}
	// If the constructor and destructor are not enough for setting up
	// and cleaning up each test, you can define the following methods:
	void SetUp() override
	{
		// Code here will be called immediately after the constructor (right
		// before each test).
		std::cout << "SetUp" << std::endl;
	}
	void TearDown() override
	{
		// Code here will be called immediately after each test (right
		// before the destructor).
		hb_vio_deinit();
		std::cout << "TearDown" << std::endl;
	}
	// Class members declared here can be used by all tests in the test suite
	uint32_t pipeline_id = 0;
	// #define HB_VIO_IPU_EN 1

	static void cb_test(uint32_t pipe_id, uint32_t event, void *data, void *userdata)
	{
		std::cout << "cb_test..." << std::endl;
	}
};

TEST_F(test_hb_vio_compatibility, hb_vio_set_callbacks_not_support)
{
	test_api_func_case("j5 will not support hb_vio_set_callbacks");
	VIO_CALLBACK_TYPE_E type = HB_VIO_PYM_CALLBACK;
	EXPECT_EQ(hb_vio_set_callbacks(pipeline_id, type, cb_test), -HB_VIO_PIPELINE_NULL_POINTER);
}

TEST_F(test_hb_vio_compatibility, hb_vio_set_param_not_support)
{
	test_api_func_case("j5 will not support hb_vio_set_param");
	VIO_INFO_TYPE_E info_type = HB_VIO_PYM_IMG_INFO;
	void *info = NULL;
	EXPECT_EQ(hb_vio_set_param(pipeline_id, info_type, info), -HB_VIO_PIPELINE_NULL_POINTER);
}

TEST_F(test_hb_vio_compatibility, hb_vio_get_param_not_support)
{
	test_api_func_case("j5 will not support hb_vio_get_param");
	VIO_INFO_TYPE_E info_type = HB_VIO_PYM_IMG_INFO;
	void *info = NULL;
	EXPECT_EQ(hb_vio_get_param(pipeline_id, info_type, info), -HB_VIO_PIPELINE_NULL_POINTER);
}

// TEST_F(test_hb_vio_compatibility, hb_vio_free_ipubuf_not_support){
// 	test_api_func_case("j5 will not support hb_vio_free_ipubuf");
// 	hb_vio_buffer_t * dst_img_info = NULL;
// 	EXPECT_EQ(hb_vio_free_ipubuf(pipeline_id, dst_img_info), -HB_VIO_INVALID_OPERATION);
// }

}
}
}