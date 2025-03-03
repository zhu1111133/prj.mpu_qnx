#include "gtest/gtest.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "vio_test_utilities.h"
#include "abnormal_vio_cfg_files_isp.h"

namespace vps
{
namespace vpm
{
namespace
{
class test_hb_vio_cfg_isp : public ::testing::Test {
    protected:
	test_hb_vio_cfg_isp()
	{
		// You can do set-up work for each test here.
	}
	~test_hb_vio_cfg_isp()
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
TEST_F(test_hb_vio_cfg_isp, isp0_input_crop_width_lt_32)
{
	test_vio_cfg(isp0_input_crop_width_lt_32, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_input_crop_height_lt_32)
{
	test_vio_cfg(isp0_input_crop_height_lt_32, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_input_crop_width_gt_input)
{
	test_vio_cfg(isp0_input_crop_width_gt_input, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_input_crop_height_gt_input)
{
	test_vio_cfg(isp0_input_crop_height_gt_input, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_input_crop_width_gt_input_begin)
{
	test_api_info("isp0 input_crop_width > width - input_crop_x ");
	test_vio_cfg(isp0_input_crop_width_gt_input_begin, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_input_crop_height_gt_input_begin)
{
	test_api_info("isp0 input_crop_height > height - input_crop_y ");
	test_vio_cfg(isp0_input_crop_height_gt_input_begin, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_input_crop_width_begin__1)
{
	test_api_info("isp0 input_crop_x -1 ");
	test_vio_cfg(isp0_input_crop_width_begin__1, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_input_crop_height_begin__1)
{
	test_api_info("isp0 input_crop_y -1 ");
	test_vio_cfg(isp0_input_crop_height_begin__1, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_input_crop_width_lt_32)
{
	test_vio_cfg(isp1_input_crop_width_lt_32, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_input_crop_height_lt_32)
{
	test_vio_cfg(isp1_input_crop_height_lt_32, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_input_crop_width_gt_input)
{
	test_vio_cfg(isp1_input_crop_width_gt_input, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_input_crop_height_gt_input)
{
	test_vio_cfg(isp1_input_crop_height_gt_input, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_input_crop_width_gt_input_begin)
{
	test_api_info("isp1 input_crop_width > width - input_crop_x ");
	test_vio_cfg(isp1_input_crop_width_gt_input_begin, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_input_crop_height_gt_input_begin)
{
	test_api_info("isp1 input_crop_height > height - input_crop_y ");
	test_vio_cfg(isp1_input_crop_height_gt_input_begin, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_input_crop_width_begin__1)
{
	test_api_info("isp1 input_crop_x -1 ");
	test_vio_cfg(isp1_input_crop_width_begin__1, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_input_crop_height_begin__1)
{
	test_api_info("isp1 input_crop_y -1 ");
	test_vio_cfg(isp1_input_crop_height_begin__1, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_input_crop_size_32_32)
{
	test_api_info("isp0 input crop size 32*32 ");
	test_vio_cfg(isp0_input_crop_size_32_32, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_isp, isp0_input_crop_size_ori)
{
	test_api_info("isp0 input crop size same as source input ");
	test_vio_cfg(isp0_input_crop_size_ori, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_isp, isp1_input_crop_size_32_32)
{
	test_api_info("isp1 input crop size 32*32 ");
	test_vio_cfg(isp1_input_crop_size_32_32, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_isp, isp1_input_crop_size_ori)
{
	test_api_info("isp1 input crop size same as source input ");
	test_vio_cfg(isp1_input_crop_size_ori, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_isp, isp0_output_crop_width_lt_32)
{
	test_vio_cfg(isp0_output_crop_width_lt_32, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_output_crop_height_lt_32)
{
	test_vio_cfg(isp0_output_crop_height_lt_32, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_output_crop_width_gt_output)
{
	test_vio_cfg(isp0_output_crop_width_gt_output, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_output_crop_height_gt_output)
{
	test_vio_cfg(isp0_output_crop_height_gt_output, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_output_crop_width_gt_output_begin)
{
	test_api_info("isp0 output_crop_width > width - output_crop_x ");
	test_vio_cfg(isp0_output_crop_width_gt_output_begin, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_output_crop_height_gt_output_begin)
{
	test_api_info("isp0 output_crop_height > height - output_crop_y ");
	test_vio_cfg(isp0_output_crop_height_gt_output_begin, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_output_crop_width_begin__1)
{
	test_api_info("isp0 output_crop_x -1 ");
	test_vio_cfg(isp0_output_crop_width_begin__1, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_output_crop_height_begin__1)
{
	test_api_info("isp0 output_crop_y -1 ");
	test_vio_cfg(isp0_output_crop_height_begin__1, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_output_crop_width_lt_32)
{
	test_vio_cfg(isp1_output_crop_width_lt_32, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_output_crop_height_lt_32)
{
	test_vio_cfg(isp1_output_crop_height_lt_32, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_output_crop_width_gt_output)
{
	test_vio_cfg(isp1_output_crop_width_gt_output, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_output_crop_height_gt_output)
{
	test_vio_cfg(isp1_output_crop_height_gt_output, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_output_crop_width_gt_output_begin)
{
	test_api_info("isp1 output_crop_width > width - output_crop_x ");
	test_vio_cfg(isp1_output_crop_width_gt_output_begin, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_output_crop_height_gt_output_begin)
{
	test_api_info("isp1 output_crop_height > height - output_crop_y ");
	test_vio_cfg(isp1_output_crop_height_gt_output_begin, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_output_crop_width_begin__1)
{
	test_api_info("isp1 output_crop_x -1 ");
	test_vio_cfg(isp1_output_crop_width_begin__1, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_output_crop_height_begin__1)
{
	test_api_info("isp1 output_crop_y -1 ");
	test_vio_cfg(isp1_output_crop_height_begin__1, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_output_crop_size_32_32)
{
	test_api_info("isp0 output crop size 32*32 ");
	test_vio_cfg(isp0_output_crop_size_32_32, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_isp, isp0_output_crop_size_ori)
{
	test_api_info("isp0 output crop size same as source input ");
	test_vio_cfg(isp0_output_crop_size_ori, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_isp, isp1_output_crop_size_32_32)
{
	test_api_info("isp1 output crop size 32*32 ");
	test_vio_cfg(isp1_output_crop_size_32_32, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_isp, isp1_output_crop_size_ori)
{
	test_api_info("isp1 output crop size same as source input ");
	test_vio_cfg(isp1_output_crop_size_ori, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_isp, isp0_input_output_crop_width_lt_32)
{
	test_vio_cfg(isp0_input_output_crop_width_lt_32, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_input_output_crop_height_lt_32)
{
	test_vio_cfg(isp0_input_output_crop_height_lt_32, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_input_output_crop_width_gt_input_crop_width)
{
	test_vio_cfg(isp0_input_output_crop_width_gt_input_crop_width, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_input_output_crop_height_gt_input_crop_height)
{
	test_vio_cfg(isp0_input_output_crop_height_gt_input_crop_height, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_input_output_crop_width_gt_input_begin)
{
	test_vio_cfg(isp0_input_output_crop_width_gt_input_begin, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_input_output_crop_height_gt_input_begin)
{
	test_vio_cfg(isp0_input_output_crop_height_gt_input_begin, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_input_output_crop_output_width_begin__1)
{
	test_vio_cfg(isp0_input_output_crop_output_width_begin__1, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_input_output_crop_output_height_begin__1)
{
	test_vio_cfg(isp0_input_output_crop_output_height_begin__1, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp0_input_output_crop_output_size_32_32)
{
	test_vio_cfg(isp0_input_output_crop_output_size_32_32, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_isp, isp0_input_output_crop_output_size_ori)
{
	test_vio_cfg(isp0_input_output_crop_output_size_ori, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_isp, isp1_input_output_crop_width_lt_32)
{
	test_vio_cfg(isp1_input_output_crop_width_lt_32, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_input_output_crop_height_lt_32)
{
	test_vio_cfg(isp1_input_output_crop_height_lt_32, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_input_output_crop_width_gt_input_crop_width)
{
	test_vio_cfg(isp1_input_output_crop_width_gt_input_crop_width, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_input_output_crop_height_gt_input_crop_height)
{
	test_vio_cfg(isp1_input_output_crop_height_gt_input_crop_height, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_input_output_crop_width_gt_input_begin)
{
	test_vio_cfg(isp1_input_output_crop_width_gt_input_begin, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_input_output_crop_height_gt_input_begin)
{
	test_vio_cfg(isp1_input_output_crop_height_gt_input_begin, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_input_output_crop_output_width_begin__1)
{
	test_vio_cfg(isp1_input_output_crop_output_width_begin__1, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_input_output_crop_output_height_begin__1)
{
	test_vio_cfg(isp1_input_output_crop_output_height_begin__1, HB_VIO_ISP_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_isp, isp1_input_output_crop_output_size_32_32)
{
	test_vio_cfg(isp1_input_output_crop_output_size_32_32, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_isp, isp1_input_output_crop_output_size_ori)
{
	test_vio_cfg(isp1_input_output_crop_output_size_ori, HB_VIO_NO_ERR);
}

}
}
}