#include "gtest/gtest.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "vio_api_test.h"
#include "vio_test_utilities.h"

namespace vps
{
namespace vpm
{
namespace
{
// The fixture for testing class hb_vio_init.
class service_test_hb_vio_init : public ::testing::Test {
    protected:
	service_test_hb_vio_init()
	{
		// You can do set-up work for each test here.
	}
	~service_test_hb_vio_init()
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
	// for hb_vio_init
};

// Tests that the hb_vio_init
TEST_F(service_test_hb_vio_init, init_pipeline_1_and_24)
{
	test_api_func_case("hb_vio_init with 1 pipe cfg");
	EXPECT_EQ(hb_vio_init(vio_cfg_pipe_1), HB_VIO_NO_ERR);
	hb_vio_deinit();
	test_api_func_case("hb_vio_init with 24 pipes cfg");
	EXPECT_EQ(hb_vio_init(vio_cfg_pipes_24), HB_VIO_NO_ERR);
}

TEST_F(service_test_hb_vio_init, init_vio_cfg_NULL)
{
	test_api_bad_case("hb_vio_init with NULL param");
	EXPECT_EQ(hb_vio_init(NULL), -HB_VIO_CLIENT_PARAM_NULL);
}

TEST_F(service_test_hb_vio_init, init_same_cfg_2_times)
{
	test_api_func_case("hb_vio_init 2 times, expect vio pipe will be start properly");

	EXPECT_EQ(hb_vio_init(vio_cfg_file), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PIPE_ALREADY_EXIST);
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			EXPECT_EQ(hb_vio_start_pipeline(i), HB_VIO_NO_ERR);
		}
	}
	sleep(1);
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			EXPECT_EQ(hb_vio_stop_pipeline(i), HB_VIO_NO_ERR);
		}
	}
}

TEST_F(service_test_hb_vio_init, init_diff_cfg_pipeid_diff)
{
	test_api_func_case("hb_vio_init 2 times, init_diff_cfg_pipeid_diff");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_init(vio_cfg_pipe_1), -HB_VIO_PIPE_ALREADY_EXIST);
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			EXPECT_EQ(hb_vio_start_pipeline(i), HB_VIO_NO_ERR);
		}
	}
	sleep(1);
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			EXPECT_EQ(hb_vio_stop_pipeline(i), HB_VIO_NO_ERR);
		}
	}
}

TEST_F(service_test_hb_vio_init, init_diff_cfg_pipeid_same)
{
	test_api_func_case("hb_vio_init 2 times, init_diff_cfg_pipeid_same");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_init(vio_cfg_pipes_24), -HB_VIO_PIPE_ALREADY_EXIST);
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			EXPECT_EQ(hb_vio_start_pipeline(i), HB_VIO_NO_ERR);
		}
	}
	sleep(1);
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			EXPECT_EQ(hb_vio_stop_pipeline(i), HB_VIO_NO_ERR);
		}
	}
}

TEST_F(service_test_hb_vio_init, init_vio_cfg_invalid)
{
	test_api_bad_case("hb_vio_init with bad string");
	EXPECT_EQ(hb_vio_init("XXX"), -HB_VIO_CLIENT_PARSER_FAIL);
}

TEST_F(service_test_hb_vio_init, init_vio_cfg_wrong_format)
{
	test_api_bad_case("hb_vio_init with wrong format cfg");
	EXPECT_EQ(hb_vio_init(vio_cfg_pipe_1_wrong_format), -HB_VIO_CLIENT_PARSER_FAIL);
}

}
}
}
