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
class test_hb_cam_misc : public ::testing::Test {
    protected:
	test_hb_cam_misc()
	{
		// You can do set-up work for each test here.
	}
	~test_hb_cam_misc()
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

TEST_F(test_hb_cam_misc, hb_cam_i2c_read)
{
	test_api_func_case("test_hb_cam_misc,hb_cam_i2c_read");
	EXPECT_EQ(hb_cam_i2c_read(0, 0x40), -HB_VIO_GET_CAMERA_HANDLE_FAIL);
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_i2c_read(0, 0x40), HB_VIO_NO_ERR);

	EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);

	EXPECT_EQ(hb_cam_i2c_read(0, 0x40), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_i2c_read(1, 0x40), -HB_VIO_GET_CAMERA_HANDLE_FAIL);
	EXPECT_EQ(hb_cam_i2c_read(24, 0x40), -HB_VIO_GET_CAMERA_HANDLE_FAIL);

	EXPECT_EQ(hb_cam_i2c_read(0, 0x999991), -HB_VIO_CAM_RAED_I2C_FAIL);

	EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
	hb_vio_deinit();
	EXPECT_EQ(hb_cam_i2c_read(0, 0x40), -HB_VIO_GET_CAMERA_HANDLE_FAIL);
}

TEST_F(test_hb_cam_misc, hb_cam_dynamic_switch_fps)
{
	test_api_func_case("test_hb_cam_misc,hb_cam_dynamic_switch_fps");
	EXPECT_EQ(hb_vio_init(dummy_sensor_cimdma_ddr_isp_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, dummy_sensor_cimdma_ddr_isp_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_dynamic_switch_fps(0, 15), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
	hb_cam_deinit(0);
	hb_vio_deinit();
}
//TODO after bypass function test OK
#if 0 
TEST_F(test_hb_cam_misc, hb_cam_bypass_enable)
{
	test_api_func_case("test_hb_cam_misc,hb_cam_bypass_enable");
	EXPECT_EQ(hb_cam_bypass_enable(0, 1), -HB_VIO_INVALID_OPERATION);
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_bypass_enable(-1, 1), -HB_VIO_CAM_PORT_ID_INVALID);
	EXPECT_EQ(hb_cam_bypass_enable(24, 1), -HB_VIO_CAM_PORT_ID_INVALID);
	EXPECT_EQ(hb_cam_bypass_enable(0, -1), -HB_VIO_CAM_PARAM_INVAID);
	EXPECT_EQ(hb_cam_bypass_enable(0, 2), -HB_VIO_CAM_PARAM_INVAID);
	hb_cam_deinit(0);
	hb_vio_deinit();
	EXPECT_EQ(hb_cam_bypass_enable(0, 1), -HB_VIO_INVALID_OPERATION);

}


TEST_F(test_hb_cam_misc, hb_cam_bypass_enable_normal)
{
	test_api_func_case("test_hb_cam_misc, hb_cam_bypass_enable_normal");
	int ret;
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);

	EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);

	EXPECT_EQ(hb_cam_bypass_enable(0, 1), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_bypass_enable(0, 0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_bypass_enable(0, 1), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_bypass_enable(0, 1), HB_VIO_NO_ERR);

	EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);

	ret = hb_cam_bypass_enable(0, 1);
	if(ret >= 0) {
		EXPECT_EQ(0, -1);
	}

	hb_cam_deinit(0);
	hb_vio_deinit();


}
#endif

TEST_F(test_hb_cam_misc, hb_cam_set_fps_ctrl)
{
	test_api_func_case("test_hb_cam_misc,hb_cam_set_fps_ctrl");
	EXPECT_EQ(hb_cam_set_fps_ctrl(0, 1 , 30, 15), -HB_VIO_INVALID_OPERATION);
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_set_fps_ctrl(-1, 1 , 30, 15), -HB_VIO_CAM_PORT_ID_INVALID);
	EXPECT_EQ(hb_cam_set_fps_ctrl(24, 1 , 30, 15), -HB_VIO_CAM_PORT_ID_INVALID);
	EXPECT_EQ(hb_cam_set_fps_ctrl(0, 2 , 30, 15), -HB_VIO_CAM_PARAM_INVAID);
	EXPECT_EQ(hb_cam_set_fps_ctrl(0, 1 , 11, 12), -HB_VIO_CAM_PARAM_INVAID);
	hb_cam_deinit(0);
	hb_vio_deinit();
	EXPECT_EQ(hb_cam_set_fps_ctrl(0, 1 , 30, 15), -HB_VIO_INVALID_OPERATION);

}

TEST_F(test_hb_cam_misc, hb_cam_set_fps_ctrl_normal)
{
	test_api_func_case("test_hb_cam_misc,hb_cam_set_fps_ctrl_normal");
	int ret;
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);

	EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);

	pym_buffer_v3_t pym_buf;
	EXPECT_EQ(hb_vio_get_data(0, HB_VIO_PYM_DATA_V3, &pym_buf), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_free_pymbuf(0, HB_VIO_PYM_DATA_V3, &pym_buf), HB_VIO_NO_ERR);

	EXPECT_EQ(hb_cam_set_fps_ctrl(0, 1, 30, 15), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_set_fps_ctrl(0, 0, 30, 15), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_set_fps_ctrl(0, 1, 30, 15), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_set_fps_ctrl(0, 1, 30, 15), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_set_fps_ctrl(0, 1, 30, 10), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_set_fps_ctrl(0, 1, 30, 10), HB_VIO_NO_ERR);

	EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);

	ret = hb_cam_set_fps_ctrl(0, 1, 30, 15);
	if(ret >= 0) {
		EXPECT_EQ(0, -1);
	}

	hb_cam_deinit(0);
	hb_vio_deinit();

}
void listen_event_callback(cam_event_t* fault_info)
{
        printf("port%d, status %d, event_id 0x%x, module_id 0x%x, event_type %d\n",
                fault_info->port,
                fault_info->status,
                fault_info->event_id,
                fault_info->module_id,
                fault_info->event_type);
}

TEST_F(test_hb_cam_misc, hb_cam_set_event_callback)
{
	test_api_func_case("test_hb_cam_misc,hb_cam_set_event_callback");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_set_event_callback(0, listen_event_callback), HB_VIO_NO_ERR);

	EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);

	pym_buffer_v3_t pym_buf;
	uint32_t pipe_mask = 1;

	for (int i = 0; i < MAX_PIPE; i++) {
	  if (BIT(i) & pipe_mask) {
		test_api_info("get_data test %u times...", get_loops);
		for (int j = 0; j < get_loops; j++) {
		  test_api_info("j=%d", j);
		  usleep(1000);
		  EXPECT_EQ(hb_vio_get_data(i, HB_VIO_PYM_DATA_V3, &pym_buf), HB_VIO_NO_ERR);
		  EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, &pym_buf), HB_VIO_NO_ERR);

		}
	  }
	}

	EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
	hb_cam_deinit(0);
	hb_vio_deinit();

}


}
}
}
