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
class service_test_hb_vio_api_not_support : public ::testing::Test {
    protected:
	service_test_hb_vio_api_not_support()
	{
		// You can do set-up work for each test here.
	}
	~service_test_hb_vio_api_not_support()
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

TEST_F(service_test_hb_vio_api_not_support, hb_vio_get_param)
{
	test_api_bad_case("hb_vio_get_param");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_get_param(0, HB_VIO_PYM_V3_IMG_INFO, NULL), -HB_VIO_NOT_SUPPORT_FUNC);
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
}

TEST_F(service_test_hb_vio_api_not_support, hb_cam_start_all)
{
	test_api_func_case("hb_cam_start_all");
	EXPECT_EQ(hb_cam_start_all(), -HB_VIO_NOT_SUPPORT_FUNC);
}

TEST_F(service_test_hb_vio_api_not_support, hb_cam_stop_all)
{
	test_api_func_case("hb_cam_stop_all");
	EXPECT_EQ(hb_cam_stop_all(), -HB_VIO_NOT_SUPPORT_FUNC);
}

TEST_F(service_test_hb_vio_api_not_support, hb_cam_reset)
{
	test_api_func_case("hb_cam_reset");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_reset(0), -HB_VIO_NOT_SUPPORT_FUNC);
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
}

TEST_F(service_test_hb_vio_api_not_support, hb_cam_power_on)
{
	test_api_func_case("hb_cam_power_on");
	EXPECT_EQ(hb_cam_power_on(0), -HB_VIO_NOT_SUPPORT_FUNC);
}

TEST_F(service_test_hb_vio_api_not_support, hb_cam_power_off)
{
	test_api_func_case("hb_cam_power_off");
	EXPECT_EQ(hb_cam_power_off(0), -HB_VIO_NOT_SUPPORT_FUNC);
}

TEST_F(service_test_hb_vio_api_not_support, hb_cam_get_img)
{
	test_api_bad_case("hb_cam_get_img");
	EXPECT_EQ(hb_cam_get_img(NULL), -HB_VIO_NOT_SUPPORT_FUNC);
}

TEST_F(service_test_hb_vio_api_not_support, hb_cam_free_img)
{
	test_api_bad_case("hb_cam_free_img");
	EXPECT_EQ(hb_cam_free_img(NULL), -HB_VIO_NOT_SUPPORT_FUNC);
}

TEST_F(service_test_hb_vio_api_not_support, hb_cam_clean_img)
{
	test_api_bad_case("hb_cam_clean_img");
	EXPECT_EQ(hb_cam_clean_img(NULL), -HB_VIO_NOT_SUPPORT_FUNC);
}

TEST_F(service_test_hb_vio_api_not_support, hb_cam_dynamic_switch_fps)
{
	test_api_bad_case("hb_cam_dynamic_switch_fps");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_dynamic_switch_fps(0, 0), -HB_VIO_NOT_SUPPORT_FUNC);
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
}

TEST_F(service_test_hb_vio_api_not_support, hb_cam_i2c_read)
{
	test_api_bad_case("hb_cam_i2c_read");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_i2c_read(0, 0), -HB_VIO_NOT_SUPPORT_FUNC);
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
}

TEST_F(service_test_hb_vio_api_not_support, hb_cam_bypass_enable)
{
	test_api_bad_case("hb_cam_bypass_enable");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	hb_cam_init(0, sensor_isp_pym_hb_j6dev);
	EXPECT_EQ(hb_cam_bypass_enable(0, 1), -HB_VIO_NOT_SUPPORT_FUNC);
	hb_cam_deinit(0);
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
}

TEST_F(service_test_hb_vio_api_not_support, hb_cam_set_fps_ctrl)
{
	test_api_bad_case("hb_cam_set_fps_ctrl");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	hb_cam_init(0, sensor_isp_pym_hb_j6dev);
	EXPECT_EQ(hb_cam_set_fps_ctrl(0, 1, 30, 15), -HB_VIO_NOT_SUPPORT_FUNC);
	hb_cam_deinit(0);
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
}


TEST_F(service_test_hb_vio_api_not_support, hb_cam_dynamic_switch_mode)
{
	test_api_bad_case("hb_cam_dynamic_switch_mode");
	EXPECT_EQ(hb_cam_dynamic_switch_mode(0, 0), -HB_VIO_NOT_SUPPORT_FUNC);
}

TEST_F(service_test_hb_vio_api_not_support, hb_cam_dynamic_switch)
{
	test_api_bad_case("hb_cam_dynamic_switch");
	EXPECT_EQ(hb_cam_dynamic_switch(0, 0, 0), -HB_VIO_NOT_SUPPORT_FUNC);
}

TEST_F(service_test_hb_vio_api_not_support, hb_cam_set_mclk)
{
	test_api_bad_case("hb_cam_set_mclk");
	EXPECT_EQ(hb_cam_set_mclk(0, 0), -HB_VIO_NOT_SUPPORT_FUNC);
}
TEST_F(service_test_hb_vio_api_not_support, hb_cam_enable_mclk)
{
	test_api_bad_case("hb_cam_enable_mclk");
	EXPECT_EQ(hb_cam_enable_mclk(0), -HB_VIO_NOT_SUPPORT_FUNC);
}
TEST_F(service_test_hb_vio_api_not_support, hb_cam_disable_mclk)
{
	test_api_bad_case("hb_cam_disable_mclk");
	EXPECT_EQ(hb_cam_disable_mclk(0), -HB_VIO_NOT_SUPPORT_FUNC);
}
TEST_F(service_test_hb_vio_api_not_support, hb_cam_extern_isp_reset)
{
	test_api_bad_case("hb_cam_extern_isp_reset");
	EXPECT_EQ(hb_cam_extern_isp_reset(0), -HB_VIO_NOT_SUPPORT_FUNC);
}
TEST_F(service_test_hb_vio_api_not_support, hb_cam_extern_isp_poweron)
{
	test_api_bad_case("hb_cam_extern_isp_poweron");
	EXPECT_EQ(hb_cam_extern_isp_poweron(0), -HB_VIO_NOT_SUPPORT_FUNC);
}
TEST_F(service_test_hb_vio_api_not_support, hb_cam_extern_isp_poweroff)
{
	test_api_bad_case("hb_cam_extern_isp_poweroff");
	EXPECT_EQ(hb_cam_extern_isp_poweroff(0), -HB_VIO_NOT_SUPPORT_FUNC);
}

TEST_F(service_test_hb_vio_api_not_support, hb_cam_i2c_read_byte)
{
	test_api_bad_case("hb_cam_i2c_read_byte");
	EXPECT_EQ(hb_cam_i2c_read_byte(0, 0), -HB_VIO_NOT_SUPPORT_FUNC);
}
TEST_F(service_test_hb_vio_api_not_support, hb_cam_i2c_write_byte)
{
	test_api_bad_case("hb_cam_i2c_write_byte");
	EXPECT_EQ(hb_cam_i2c_write_byte(0, 0, 0), -HB_VIO_NOT_SUPPORT_FUNC);
}
TEST_F(service_test_hb_vio_api_not_support, hb_cam_i2c_block_write)
{
	test_api_bad_case("hb_cam_i2c_block_write");
	EXPECT_EQ(hb_cam_i2c_block_write(0, 0, 0, NULL, 0), -HB_VIO_NOT_SUPPORT_FUNC);
}
TEST_F(service_test_hb_vio_api_not_support, hb_cam_i2c_block_read)
{
	test_api_bad_case("hb_cam_i2c_block_read");
	EXPECT_EQ(hb_cam_i2c_block_read(0, 0, 0, NULL, 0), -HB_VIO_NOT_SUPPORT_FUNC);
}
TEST_F(service_test_hb_vio_api_not_support, hb_cam_spi_block_write)
{
	test_api_bad_case("hb_cam_spi_block_write");
	EXPECT_EQ(hb_cam_spi_block_write(0, 0, 0, NULL, 0), -HB_VIO_NOT_SUPPORT_FUNC);
}
TEST_F(service_test_hb_vio_api_not_support, hb_cam_spi_block_read)
{
	test_api_bad_case("hb_cam_spi_block_read");
	EXPECT_EQ(hb_cam_spi_block_read(0, 0, 0, NULL, 0), -HB_VIO_NOT_SUPPORT_FUNC);
}

TEST_F(service_test_hb_vio_api_not_support, hb_cam_get_fps)
{
	test_api_bad_case("hb_cam_get_fps");
	uint32_t fps;
	EXPECT_EQ(hb_vio_init(vio_cfg_file), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_get_fps(0, &fps), -HB_VIO_NOT_SUPPORT_FUNC);
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
}


TEST_F(service_test_hb_vio_api_not_support, hb_cam_get_stat_info)
{
	test_api_bad_case("hb_cam_get_stat_info");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_get_stat_info(0, NULL), -HB_VIO_NOT_SUPPORT_FUNC);
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
}

TEST_F(service_test_hb_vio_api_not_support, hb_cam_i2c_write)
{
	test_api_bad_case("hb_cam_i2c_write");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_i2c_write(0, 0, 0), -HB_VIO_NOT_SUPPORT_FUNC);
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
}

TEST_F(service_test_hb_vio_api_not_support, hb_cam_ipi_reset)
{
	test_api_bad_case("hb_cam_ipi_reset");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_ipi_reset(0, 0, 0), -HB_VIO_NOT_SUPPORT_FUNC);
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
}

TEST_F(service_test_hb_vio_api_not_support, hb_vio_pause_pipeline)
{
	test_api_bad_case("hb_vio_pause_pipeline");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_pause_pipeline(0), -HB_VIO_NOT_SUPPORT_FUNC);
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
}

TEST_F(service_test_hb_vio_api_not_support, hb_vio_resume_pipeline)
{
	test_api_bad_case("hb_vio_resume_pipeline");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_resume_pipeline(0), -HB_VIO_NOT_SUPPORT_FUNC);
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
}



TEST_F(service_test_hb_vio_api_not_support, hb_vio_set_callbacks)
{
	test_api_bad_case("hb_vio_set_callbacks");
	data_cb cb = NULL;
	VIO_CALLBACK_TYPE_E type;
	EXPECT_EQ(hb_vio_set_callbacks(0, type, cb), -HB_VIO_NOT_SUPPORT_FUNC);
}
TEST_F(service_test_hb_vio_api_not_support, hb_vio_set_param)
{
	test_api_bad_case("hb_vio_set_param");
	VIO_INFO_TYPE_E type;
	EXPECT_EQ(hb_vio_set_param(0, type, NULL), -HB_VIO_NOT_SUPPORT_FUNC);
}
TEST_F(service_test_hb_vio_api_not_support, hb_vio_free_ipubuf)
{
	test_api_bad_case("hb_vio_free_ipubuf");
	EXPECT_EQ(hb_vio_free_ipubuf(0, NULL), -HB_VIO_NOT_SUPPORT_FUNC);
}

TEST_F(service_test_hb_vio_api_not_support, hb_vio_free_ispbuf)
{
	test_api_bad_case("hb_vio_free_ispbuf");
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_free_ispbuf(0, NULL), -HB_VIO_NOT_SUPPORT_FUNC);
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
}
TEST_F(service_test_hb_vio_api_not_support, hb_vio_raw_dump)
{
	test_api_bad_case("hb_vio_raw_dump");
	EXPECT_EQ(hb_vio_raw_dump(0, NULL, NULL), -HB_VIO_NOT_SUPPORT_FUNC);
}
TEST_F(service_test_hb_vio_api_not_support, hb_vio_raw_feedback)
{
	test_api_bad_case("hb_vio_raw_feedback");
	EXPECT_EQ(hb_vio_raw_feedback(0, NULL, NULL), -HB_VIO_NOT_SUPPORT_FUNC);
}

TEST_F(service_test_hb_vio_api_not_support, hb_vio_run_gdc)
{
	test_api_bad_case("hb_vio_run_gdc");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_run_gdc(0, NULL, NULL, 0), -HB_VIO_NOT_SUPPORT_FUNC);
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
}

TEST_F(service_test_hb_vio_api_not_support, hb_vio_run_gdc_opt)
{
	test_api_bad_case("hb_vio_run_gdc_opt");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_run_gdc_opt(0, 0, NULL, NULL, 0), -HB_VIO_NOT_SUPPORT_FUNC);
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
}

TEST_F(service_test_hb_vio_api_not_support, hb_vio_set_gdc_cfg)
{
	test_api_bad_case("hb_vio_set_gdc_cfg");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), HB_VIO_NO_ERR);
	uint32_t cfg_buf;
	EXPECT_EQ(hb_vio_set_gdc_cfg(0, &cfg_buf, 4000), -HB_VIO_NOT_SUPPORT_FUNC);
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
}

TEST_F(service_test_hb_vio_api_not_support, hb_vio_set_gdc_cfg_opt)
{
	test_api_bad_case("hb_vio_set_gdc_cfg_opt");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), HB_VIO_NO_ERR);
	uint32_t cfg_buf;
	EXPECT_EQ(hb_vio_set_gdc_cfg_opt(0, 0, &cfg_buf, 4000), -HB_VIO_NOT_SUPPORT_FUNC);
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
}

TEST_F(service_test_hb_vio_api_not_support, hb_vio_run_gdc_adv_user)
{
	test_api_bad_case("hb_vio_run_gdc_adv_user");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), HB_VIO_NO_ERR);
	uint32_t cfg_buf;
	EXPECT_EQ(hb_vio_run_gdc_adv_user(0, 0, NULL, NULL, NULL, 0), -HB_VIO_NOT_SUPPORT_FUNC);
	EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
}

}
}
}
