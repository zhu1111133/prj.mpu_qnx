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
class service_test_hb_cam_deinit : public ::testing::Test {
    protected:
	service_test_hb_cam_deinit()
	{
		// You can do set-up work for each test here.
	}
	~service_test_hb_cam_deinit()
	{
		// You can do clean-up work that doesn't throw exceptions here.
	}
};

TEST_F(service_test_hb_cam_deinit, deinit_normal)
{
	test_api_func_case("service_test_hb_cam_deinit, deinit_normal");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
	hb_vio_deinit();
}

TEST_F(service_test_hb_cam_deinit, deinit_mismatch_index)
{
	test_api_func_case("service_test_hb_cam_deinit, deinit_mismatch_index");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_deinit(1), -HB_VIO_CAM_CFG_INDEX_INVALID);
	hb_cam_deinit(0);
	hb_vio_deinit();
}

TEST_F(service_test_hb_cam_deinit, before_init)
{
	test_api_func_case("service_test_hb_cam_deinit, before_init");
	EXPECT_EQ(hb_cam_deinit(0), -HB_VIO_INVALID_OPERATION);
}

TEST_F(service_test_hb_cam_deinit, deinit_two_times)
{
	test_api_func_case("service_test_hb_cam_deinit, deinit_two_times");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_deinit(0), -HB_VIO_INVALID_OPERATION);
	hb_vio_deinit();
}

TEST_F(service_test_hb_cam_deinit, deinit_index_100)
{
	test_api_func_case("service_test_hb_cam_deinit, deinit_index_100");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_deinit(100), -HB_VIO_CAM_CFG_INDEX_INVALID);
	hb_cam_deinit(0);
	hb_vio_deinit();
}

}
}
}