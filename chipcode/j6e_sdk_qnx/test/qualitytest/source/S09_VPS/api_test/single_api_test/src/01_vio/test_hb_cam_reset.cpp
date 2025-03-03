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
class test_hb_cam_reset : public ::testing::Test {
    protected:
	test_hb_cam_reset()
	{
		// You can do set-up work for each test here.
	}
	~test_hb_cam_reset()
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

TEST_F(test_hb_cam_reset, reset_normal)
{
	test_api_func_case("test_hb_cam_reset,reset_normal");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);

	test_api_func_case("test_hb_cam_reset,before reset");
	EXPECT_EQ(hb_cam_reset(0), HB_VIO_NO_ERR);
	test_api_func_case("test_hb_cam_reset,after reset");

	EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);

	EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
	hb_vio_deinit();
}

TEST_F(test_hb_cam_reset, reset_not_start_port)
{
	test_api_func_case("test_hb_cam_reset,reset_not_start_port");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	test_api_func_case("test_hb_cam_reset,before reset");
	EXPECT_EQ(hb_cam_reset(1), -HB_VIO_GET_CAMERA_HANDLE_FAIL);
	test_api_func_case("test_hb_cam_reset,after reset");
	EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
	hb_vio_deinit();
}

TEST_F(test_hb_cam_reset, reset_invalid_port)
{
	test_api_func_case("test_hb_cam_reset,reset_invalid_port");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
	test_api_func_case("test_hb_cam_reset,before reset");
	EXPECT_EQ(hb_cam_reset(1), -HB_VIO_GET_CAMERA_HANDLE_FAIL);
	test_api_func_case("test_hb_cam_reset,after reset");
	EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
	hb_vio_deinit();
}

TEST_F(test_hb_cam_reset, reset_out_max_port)
{
	test_api_func_case("test_hb_cam_reset,reset_out_max_port");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
	test_api_func_case("test_hb_cam_reset,before reset");
	EXPECT_EQ(hb_cam_reset(24), -HB_VIO_CAM_PORT_ID_INVALID);
	test_api_func_case("test_hb_cam_reset,after reset");
	EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
	hb_vio_deinit();
}

TEST_F(test_hb_cam_reset, reset_before_start)
{
	test_api_func_case("test_hb_cam_reset,reset_before_start");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	test_api_func_case("test_hb_cam_reset,before reset");
	EXPECT_EQ(hb_cam_reset(0), HB_VIO_NO_ERR);
	test_api_func_case("test_hb_cam_reset,after reset");
	EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
	hb_vio_deinit();
}

TEST_F(test_hb_cam_reset, reset_after_stop)
{
	test_api_func_case("test_hb_cam_reset,reset_after_stop");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
	test_api_func_case("test_hb_cam_reset,before reset");
	EXPECT_EQ(hb_cam_reset(0), HB_VIO_NO_ERR);
	test_api_func_case("test_hb_cam_reset,after reset");
	EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
	hb_vio_deinit();
}

TEST_F(test_hb_cam_reset, reset_before_init)
{
	test_api_func_case("test_hb_cam_reset,reset_before_init");
	test_api_func_case("test_hb_cam_reset,before reset");
	EXPECT_EQ(hb_cam_reset(0), -HB_VIO_GET_CAMERA_HANDLE_FAIL);
	test_api_func_case("test_hb_cam_reset,after reset");
}

TEST_F(test_hb_cam_reset, reset_after_deinit)
{
	test_api_func_case("test_hb_cam_reset,reset_after_deinit");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);

	EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);

	EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
	hb_vio_deinit();

	test_api_func_case("test_hb_cam_reset,before reset");
	EXPECT_EQ(hb_cam_reset(0), -HB_VIO_GET_CAMERA_HANDLE_FAIL);
	test_api_func_case("test_hb_cam_reset,after reset");
}

}
}
}
