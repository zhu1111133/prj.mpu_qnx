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
class service_test_hb_cam_init : public ::testing::Test {
    protected:
	service_test_hb_cam_init()
	{
		// You can do set-up work for each test here.
	}
	~service_test_hb_cam_init()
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
#if 1
TEST_F(service_test_hb_cam_init, init_normal)
{
	test_api_func_case("service_test_hb_cam_init,init_normal");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	hb_cam_deinit(0);
	hb_vio_deinit();
}

TEST_F(service_test_hb_cam_init, init_cfg_index_invalid)
{
	test_api_func_case("service_test_hb_cam_init,init_cfg_index_invalid");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(-1, sensor_isp_pym_hb_j6dev), -HB_VIO_CAM_CFG_INDEX_INVALID);
	EXPECT_EQ(hb_cam_init(1 + VIN_MAX_CONFIG_INDEX, sensor_isp_pym_hb_j6dev),
		  -HB_VIO_CAM_CFG_INDEX_INVALID);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	hb_cam_deinit(0);
	hb_vio_deinit();
}

TEST_F(service_test_hb_cam_init, init_cfg_file_null)
{
	test_api_func_case("service_test_hb_cam_init,init_cfg_file_null");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, NULL), -HB_VIO_CLIENT_PARAM_NULL);
	hb_cam_deinit(0);
	hb_vio_deinit();
}

TEST_F(service_test_hb_cam_init, init_cfg_file_no_exist)
{
	test_api_func_case("service_test_hb_cam_init,init_cfg_file_no_exist");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, "/app/no_exist/hb_j6dev.json"), -HB_VIO_CAM_INIT_FAIL);
	hb_cam_deinit(0);
	hb_vio_deinit();
}

TEST_F(service_test_hb_cam_init, init_cfg_file_format_error)
{
	test_api_func_case("service_test_hb_cam_init,init_cfg_file_format_error");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(
		hb_cam_init(
			0,
			"/app/testcase/S09_VPS/testsuite/cfg/vio_api/hbn_sen_cim_raw_isp0_pym0_wrong_format/hb_j6dev.json"),
		-HB_VIO_CAM_INIT_FAIL);
	hb_cam_deinit(0);
	hb_vio_deinit();
}

TEST_F(service_test_hb_cam_init, init_wrong_sensor)
{
	test_api_func_case("service_test_hb_cam_init,init_wrong_sensor");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(
		hb_cam_init(
			0,
			"/app/testcase/S09_VPS/testsuite/cfg/vio_api/hbn_sen_cim_raw_isp0_pym0_wrong_sensor/hb_j6dev.json"),
		-HB_VIO_CAM_INIT_FAIL);
	hb_cam_deinit(0);
	hb_vio_deinit();
}

TEST_F(service_test_hb_cam_init, init_two_times)
{
	test_api_func_case("service_test_hb_cam_init,init_two_times");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), -HB_VIO_PIPE_ALREADY_EXIST);
	hb_cam_deinit(0);
	hb_cam_deinit(0);
	hb_vio_deinit();
}
#endif

}
}
}
