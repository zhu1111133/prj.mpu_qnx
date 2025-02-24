#include "gtest/gtest.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "vio_api_test.h"
#include "vio_test_utilities.h"
#include "hb_vpfhl_interface.h"
#include "hb_vpfhl_common.h"

namespace vps
{
namespace vpm
{
namespace
{
// The fixture for testing class gdcInit.
class param_test_hb_gdc_init : public ::testing::Test {
    protected:
	param_test_hb_gdc_init()
	{
		// You can do set-up work for each test here.
	}
	~param_test_hb_gdc_init()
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
		std::cout << "TearDown" << std::endl;
	}
	// Class members declared here can be used by all tests in the test suite
	// for gdcInit
};

// Tests that the gdcInit
TEST_F(param_test_hb_gdc_init, api_gdc_gdcInit)
{
	test_api_func_case("param_test_hb_gdc_init, api_gdc_gdcInit");
	hbn_vnode_handle_t gdc_handle;

	// init gdc hw_id 0
	gdc_handle = gdcInit(0);
	EXPECT_NE(gdc_handle, 0);
	EXPECT_NE(gdc_handle, -HB_VPFHL_GDC_OPEN_DEV_FAIL);
	EXPECT_EQ(gdcDeinit(gdc_handle), 0);
}


TEST_F(param_test_hb_gdc_init, api_gdc_gdcInit_one_hw_id_24_times)
{
	test_api_func_case("param_test_hb_gdc_init, api_gdc_gdcInit_one_hw_id_16_times");
	hbn_vnode_handle_t gdc_handle;
	hbn_vnode_handle_t gdc_handle_table[24];
	for (int i = 0; i < 24; i++) {
		// init gdc hw_id 0
		gdc_handle = gdcInit(0);
		test_api_func_case("loop i = %d, gdc_handle = %ld is inited", i, gdc_handle);
		ASSERT_NE(gdc_handle, 0);
		ASSERT_NE(gdc_handle, -HB_VPFHL_GDC_OPEN_DEV_FAIL);
		gdc_handle_table[i] = gdc_handle;
	}
	for (int i = 0; i < 24; i++) {
		// deinit gdc hw_id 0
		EXPECT_EQ(gdcDeinit(gdc_handle_table[i]), 0);
	}
}


TEST_F(param_test_hb_gdc_init, api_gdc_gdcInit_one_hw_id_more_than_24_times)
{
	test_api_func_case("param_test_hb_gdc_init, api_gdc_gdcInit_one_hw_id_more_than_24_times");
	hbn_vnode_handle_t gdc_handle;
	hbn_vnode_handle_t gdc_handle_table[24];
	for (int i = 0; i < 25; i++) {
		// init gdc hw_id 0
		gdc_handle = gdcInit(0);

		if (i != 24) {
			test_api_func_case("loop i = %d, gdc_handle = %ld is inited", i, gdc_handle);
			ASSERT_NE(gdc_handle, 0);
			ASSERT_NE(gdc_handle, -HB_VPFHL_GDC_OPEN_DEV_FAIL);
			gdc_handle_table[i] = gdc_handle;
		}
		else {
			test_api_func_case("loop i = %d, gdc_handle = %ld", i, gdc_handle);
			ASSERT_EQ(gdc_handle, -HB_VPFHL_GDC_OPEN_DEV_FAIL);
		}
	}
	for (int i = 0; i < 24; i++) {
		// deinit gdc hw_id 0
		EXPECT_EQ(gdcDeinit(gdc_handle_table[i]), 0);
	}
}

TEST_F(param_test_hb_gdc_init, api_gdc_gdcInit_hw_id_2)
{
	test_api_func_case("param_test_hb_gdc_init, api_gdc_gdcInit_hw_id_2");
	hbn_vnode_handle_t gdc_handle;

	// init gdc hw_id 0
	gdc_handle = gdcInit(2);
	EXPECT_EQ(gdc_handle, -HB_VPFHL_GDC_OPEN_DEV_FAIL);
}


TEST_F(param_test_hb_gdc_init, api_gdc_gdcInit_hw_id_1)
{
	test_api_func_case("param_test_hb_gdc_init, api_gdc_gdcInit_hw_id_1");
	hbn_vnode_handle_t gdc_handle;

	// init gdc hw_id 0
	gdc_handle = gdcInit(1);
	EXPECT_EQ(gdc_handle, -HB_VPFHL_GDC_OPEN_DEV_FAIL);
}


}
}
}
