#include "gtest/gtest.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "vio_test_utilities.h"
#include "abnormal_vio_cfg_files_gdc.h"

namespace vps
{
namespace vpm
{
namespace
{
class test_hb_vio_cfg_gdc : public ::testing::Test {
    protected:
	test_hb_vio_cfg_gdc()
	{
		// You can do set-up work for each test here.
	}
	~test_hb_vio_cfg_gdc()
	{
		// You can do clean-up work that doesn't throw exceptions here.
	}

	void test_vio_cfg(const char *vio_cfg, int err_code)
	{
		EXPECT_EQ(hb_vio_init(vio_cfg), -err_code);
		hb_vio_deinit();
	}
};

// test vio cfg with bad params
TEST_F(test_hb_vio_cfg_gdc, gdc_input_width_lt_32)
{
	test_vio_cfg(gdc_input_width_lt_32, HB_VIO_GDC_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_gdc, gdc_input_height_lt_32)
{
	test_vio_cfg(gdc_input_height_lt_32, HB_VIO_GDC_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_gdc, gdc_output_width_lt_32)
{
	test_vio_cfg(gdc_output_width_lt_32, HB_VIO_GDC_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_gdc, gdc_output_height_lt_32)
{
	test_vio_cfg(gdc_output_height_lt_32, HB_VIO_GDC_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_gdc, gdc_input_width_gt_4096)
{
	test_vio_cfg(gdc_input_width_gt_4096, HB_VIO_GDC_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_gdc, gdc_input_height_gt_4096)
{
	test_vio_cfg(gdc_input_height_gt_4096, HB_VIO_GDC_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_gdc, gdc_output_width_gt_4096)
{
	test_vio_cfg(gdc_output_width_gt_4096, HB_VIO_GDC_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_gdc, gdc_output_height_gt_4096)
{
	test_vio_cfg(gdc_output_height_gt_4096, HB_VIO_GDC_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_gdc, gdc_input_size_eq_32_32)
{
	test_vio_cfg(gdc_input_size_eq_32_32, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_gdc, gdc_output_size_eq_32_32)
{
	test_vio_cfg(gdc_output_size_eq_32_32, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_gdc, gdc_input_size_eq_4096_4096)
{
	test_vio_cfg(gdc_input_size_eq_4096_4096, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_gdc, gdc_output_size_eq_4096_4096)
{
	test_vio_cfg(gdc_output_size_eq_4096_4096, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_gdc, gdc_buf_num_0)
{
	test_vio_cfg(gdc_buf_num_0, HB_VIO_GDC_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_gdc, gdc_fb_buf_num_0)
{
	test_vio_cfg(gdc_fb_buf_num_0, HB_VIO_NO_ERR);
}

}
}
}