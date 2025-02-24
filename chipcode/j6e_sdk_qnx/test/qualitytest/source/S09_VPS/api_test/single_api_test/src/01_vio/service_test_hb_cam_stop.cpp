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
// The fixture for testing class hb_vio_deinit.
class service_test_hb_cam_stop : public ::testing::Test {
    protected:
	service_test_hb_cam_stop()
	{
		// You can do set-up work for each test here.
	}
	~service_test_hb_cam_stop()
	{
		// You can do clean-up work that doesn't throw exceptions here.
	}
};

TEST_F(service_test_hb_cam_stop, stop_normal)
{
	test_api_func_case("service_test_hb_cam_stop, stop_normal");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
	hb_vio_deinit();
}

TEST_F(service_test_hb_cam_stop, stop_invalid_port)
{
	test_api_func_case("service_test_hb_cam_stop, stop_invalid_port");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_stop(1), -HB_VIO_INVALID_OPERATION);
	EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
	hb_vio_deinit();
}

TEST_F(service_test_hb_cam_stop, stop_out_max_port)
{
	test_api_func_case("stop_invalid_port, stop_out_max_port");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_stop(24), -HB_VIO_CAM_PORT_ID_INVALID);
	EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
	hb_vio_deinit();
}

TEST_F(service_test_hb_cam_stop, stop_before_init)
{
	test_api_func_case("service_test_hb_cam_stop, stop_before_init");
	EXPECT_EQ(hb_cam_stop(0), -HB_VIO_INVALID_OPERATION);
}

TEST_F(service_test_hb_cam_stop, stop_before_start)
{
	test_api_func_case("service_test_hb_cam_stop, stop_before_start");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_stop(0), -HB_VIO_INVALID_OPERATION);
	EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
	hb_vio_deinit();
}

TEST_F(service_test_hb_cam_stop, stop_after_deinit)
{
	test_api_func_case("service_test_hb_cam_stop, stop_after_deinit");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_stop(0), -HB_VIO_INVALID_OPERATION);
	hb_vio_deinit();
}

TEST_F(service_test_hb_cam_stop, stop_two_times)
{
	test_api_func_case("service_test_hb_cam_stop, stop_two_times");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
	hb_vio_deinit();
}

}
}
}