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
// The fixture for testing class gdcDeinit.
class param_test_hb_gdc_deinit : public ::testing::Test {
    protected:
	param_test_hb_gdc_deinit()
	{
		// You can do set-up work for each test here.
	}
	~param_test_hb_gdc_deinit()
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
	// for gdcDeinit
};

// Tests that the gdcDeinit
TEST_F(param_test_hb_gdc_deinit, api_gdc_gdcDeinit)
{
	test_api_func_case("param_test_hb_gdc_deinit, api_gdc_gdcDeinit");
	hbn_vnode_handle_t gdc_handle;

	// init gdc hw_id 0
	gdc_handle = gdcInit(0);

	// deinit
	EXPECT_EQ(gdcDeinit(gdc_handle), 0);
}


TEST_F(param_test_hb_gdc_deinit, api_gdc_gdcDeinit_one_hw_id_repeatedly)
{
	test_api_func_case("param_test_hb_gdc_deinit, api_gdc_gdcDeinit_one_hw_id_repeatedly");
	hbn_vnode_handle_t gdc_handle;
	int ret;
	// init gdc hw_id 0
	gdc_handle = gdcInit(0);
	EXPECT_NE(gdc_handle, 0);
	EXPECT_NE(gdc_handle, -HB_VPFHL_GDC_OPEN_DEV_FAIL);
	
	// deinit repeatly
	ret = gdcDeinit(gdc_handle);
	EXPECT_EQ(ret, 0);
	ret = gdcDeinit(gdc_handle);
	EXPECT_NE(ret, 0);
}


TEST_F(param_test_hb_gdc_deinit, api_gdc_gdcDeinit_invalid_gdc_handle)
{
	test_api_func_case("param_test_hb_gdc_deinit, api_gdc_gdcDeinit_invalid_gdc_handle");
	hbn_vflow_handle_t gdc_handle = 0;
	// init gdc
	gdc_handle = gdcInit(0);

	// deinit
	EXPECT_NE(gdcDeinit(gdc_handle + 1), 0);
	gdcDeinit(gdc_handle);
}


}
}
}
