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
class param_test_hb_cam_init : public ::testing::Test {
    protected:
	param_test_hb_cam_init()
	{
		// You can do set-up work for each test here.
	}
	~param_test_hb_cam_init()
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
TEST_F(param_test_hb_cam_init, hb_cam_init_deserial_name_of_max96719)
{
	test_api_func_case("param_test_hb_cam_init, hb_cam_init_deserial_name_of_max96719");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_LT(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	hb_cam_deinit(0);
	hb_vio_deinit();
}


TEST_F(param_test_hb_cam_init, hb_cam_init_deserial_addr_of_0x81)
{
	test_api_func_case("param_test_hb_cam_init, hb_cam_init_deserial_addr_of_0x81");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_LT(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	hb_cam_deinit(0);
	hb_vio_deinit();
}


TEST_F(param_test_hb_cam_init, hb_cam_init_port_0_serial_addr_of_0x81)
{
	test_api_func_case("param_test_hb_cam_init, hb_cam_init_port_0_serial_addr_of_0x81");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_LT(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	hb_cam_deinit(0);
	hb_vio_deinit();
}


TEST_F(param_test_hb_cam_init, hb_cam_init_port_0_eeprom_addr_of_0x81)
{
	test_api_func_case("param_test_hb_cam_init, hb_cam_init_port_0_eeprom_addr_of_0x81");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_LT(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	hb_cam_deinit(0);
	hb_vio_deinit();
}


TEST_F(param_test_hb_cam_init, hb_cam_init_port_0_isp_addr_of_0x81)
{
	test_api_func_case("param_test_hb_cam_init, hb_cam_init_port_0_isp_addr_of_0x81");
    const char *sensor_isp_pym_hb_j6dev_with_wrong_isp_addr = "/app/testcase/S09_VPS/testsuite/cfg/vio_api/hb_j6dev_with_wrong_isp_addr.json";
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	//coverity[overrun-buffer-val:SUPPRESS]
	EXPECT_LT(hb_cam_init(0, sensor_isp_pym_hb_j6dev_with_wrong_isp_addr), HB_VIO_NO_ERR);
	hb_cam_deinit(0);
	hb_vio_deinit();
}


TEST_F(param_test_hb_cam_init, hb_cam_init_port_0_sensor_addr_of_0x81)
{
	test_api_func_case("param_test_hb_cam_init, hb_cam_init_port_0_sensor_addr_of_0x81");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_LT(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	hb_cam_deinit(0);
	hb_vio_deinit();
}


TEST_F(param_test_hb_cam_init, hb_cam_init_port_0_sensor_name_of_ar0800std)
{
	test_api_func_case("param_test_hb_cam_init, hb_cam_init_port_0_sensor_name_of_ar0800std");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_LT(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	hb_cam_deinit(0);
	hb_vio_deinit();
}


TEST_F(param_test_hb_cam_init, hb_cam_init_port_0_sensor_mode_of_1000)
{
	test_api_func_case("param_test_hb_cam_init, hb_cam_init_port_0_sensor_mode_of_1000");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_LT(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	hb_cam_deinit(0);
	hb_vio_deinit();
}


TEST_F(param_test_hb_cam_init, hb_cam_init_port_0_width_of_8193)
{
	test_api_func_case("param_test_hb_cam_init, hb_cam_init_port_0_width_of_8193");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_LT(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	hb_cam_deinit(0);
	hb_vio_deinit();
}


TEST_F(param_test_hb_cam_init, hb_cam_init_port_0_height_of_4097)
{
	test_api_func_case("param_test_hb_cam_init, hb_cam_init_port_0_height_of_4097");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_LT(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	hb_cam_deinit(0);
	hb_vio_deinit();
}


TEST_F(param_test_hb_cam_init, hb_cam_init_port_0_extra_mode_of_1000)
{
	test_api_func_case("param_test_hb_cam_init, hb_cam_init_port_0_extra_mode_of_1000");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_LT(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	hb_cam_deinit(0);
	hb_vio_deinit();
}


TEST_F(param_test_hb_cam_init, hb_cam_init_port_0_config_index_of_1000)
{
	test_api_func_case("param_test_hb_cam_init, hb_cam_init_port_0_config_index_of_1000");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_LT(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	hb_cam_deinit(0);
	hb_vio_deinit();
}


TEST_F(param_test_hb_cam_init, hb_cam_init_port_0_deserial_index_of_1000)
{
	test_api_func_case("param_test_hb_cam_init, hb_cam_init_port_0_deserial_index_of_1000");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_LT(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	hb_cam_deinit(0);
	hb_vio_deinit();
}


TEST_F(param_test_hb_cam_init, hb_cam_init_port_0_deserial_port_of_1000)
{
	test_api_func_case("param_test_hb_cam_init, hb_cam_init_port_0_deserial_port_of_1000");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_LT(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	hb_cam_deinit(0);
	hb_vio_deinit();
}


TEST_F(param_test_hb_cam_init, hb_cam_init_port_0_calib_lname_of_hb_j6dev)
{
	test_api_func_case("param_test_hb_cam_init, hb_cam_init_port_0_calib_lname_of_hb_j6dev");
    const char *sensor_isp_pym_hb_j6dev_with_wrong_calib_lname = "/app/testcase/S09_VPS/testsuite/cfg/vio_api/hb_j6dev_with_wrong_calib_lname.json";
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
    //coverity[overrun-buffer-val:SUPPRESS]
	EXPECT_LT(hb_cam_init(0, sensor_isp_pym_hb_j6dev_with_wrong_calib_lname), HB_VIO_NO_ERR);
	hb_cam_deinit(0);
	hb_vio_deinit();
}

}
}
}
