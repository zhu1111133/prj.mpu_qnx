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
// The fixture for testing class pymInit.
class param_test_hb_pym_init : public ::testing::Test {
    protected:
	param_test_hb_pym_init()
	{
		// You can do set-up work for each test here.
	}
	~param_test_hb_pym_init()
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
	// for pymInit
};

// Tests that the pymInit
TEST_F(param_test_hb_pym_init, api_pym_pymInit_by_order)
{
	test_api_func_case("param_test_hb_pym_init, api_pym_pymInit_by_order");
	hbn_vflow_handle_t pym0_handle = 0 , pym1_handle = 0, pym4_handle = 0;
	// init pym0
	pym0_handle = pymInit(0);
	EXPECT_NE(pym0_handle, 0);
	EXPECT_NE(pym0_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	
	// init pym1
	pym1_handle = pymInit(1);
	EXPECT_NE(pym1_handle, 0);
	EXPECT_NE(pym1_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	
	// init pym4
	pym4_handle = pymInit(4);
	EXPECT_NE(pym4_handle, 0);
	EXPECT_NE(pym4_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
    pymDeinit(pym0_handle);
    pymDeinit(pym1_handle);
    pymDeinit(pym4_handle);
}


TEST_F(param_test_hb_pym_init, api_pym_pymInit_one_hw_id_repeatedly)
{
	test_api_func_case("param_test_hb_pym_init, api_pym_pymInit_one_hw_id_repeatedly");
	hbn_vflow_handle_t pym_handle = 0;
	// init pym0
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	pymDeinit(pym_handle);
	// init pym0
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
	pymDeinit(pym_handle);
	// init pym0
	pym_handle = pymInit(0);
	EXPECT_NE(pym_handle, 0);
	EXPECT_NE(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
    pymDeinit(pym_handle);
}


TEST_F(param_test_hb_pym_init, api_pym_pymInit_nonexistent_hw_id)
{
	test_api_func_case("param_test_hb_pym_init, api_pym_pymInit_nonexistent_hw_id");
	hbn_vflow_handle_t pym_handle = 0;
	// init pym
	pym_handle = pymInit(6);
	EXPECT_EQ(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
}


TEST_F(param_test_hb_pym_init, api_pym_pymInit_nonexistent_hw_id_on_J6E)
{
	test_api_func_case("param_test_hb_pym_init, api_pym_pymInit_nonexistent_hw_id_on_J6E");
	hbn_vflow_handle_t pym_handle = 0;
	// init pym
	pym_handle = pymInit(3);
	EXPECT_EQ(pym_handle, -HB_VPFHL_PYM_OPEN_DEV_FAIL);
}


}
}
}
