#include "gtest/gtest.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "vio_test_utilities.h"
#include "abnormal_vio_cfg_files_pym.h"

namespace vps
{
namespace vpm
{
namespace
{
class test_hb_vio_cfg_pym : public ::testing::Test {
    protected:
	test_hb_vio_cfg_pym()
	{
		// You can do set-up work for each test here.
	}
	~test_hb_vio_cfg_pym()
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
TEST_F(test_hb_vio_cfg_pym, pym0_src_in_width_gt_input)
{
	test_vio_cfg(pym0_src_in_width_gt_input, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym0_src_in_height_gt_input)
{
	test_vio_cfg(pym0_src_in_height_gt_input, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym0_src_in_width_lt_input)
{
	test_vio_cfg(pym0_src_in_width_lt_input, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_src_in_height_lt_input)
{
	test_vio_cfg(pym0_src_in_height_lt_input, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_src_in_size_eq_input)
{
	test_vio_cfg(pym0_src_in_size_eq_input, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym0_src_region_width_gt_src_in)
{
	test_vio_cfg(pym0_src_region_width_gt_src_in, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_src_region_height_gt_src_in)
{
	test_vio_cfg(pym0_src_region_height_gt_src_in, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_src_region_width_lt_32)
{
	test_vio_cfg(pym0_src_region_width_lt_32, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_src_region_height_lt_32)
{
	test_vio_cfg(pym0_src_region_height_lt_32, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_src_region_size_eq_32_32)
{
	test_vio_cfg(pym0_src_region_size_eq_32_32, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym0_src_region_width_gt_src_in_begin)
{
	test_vio_cfg(pym0_src_region_width_gt_src_in_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_src_region_height_gt_src_in_begin)
{
	test_vio_cfg(pym0_src_region_height_gt_src_in_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_src_start_top__1)
{
	test_vio_cfg(pym0_src_start_top__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_src_start_left__1)
{
	test_vio_cfg(pym0_src_start_left__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_src_in_stride_y_50)
{
	test_vio_cfg(pym0_src_in_stride_y_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_src_in_stride_uv_50)
{
	test_vio_cfg(pym0_src_in_stride_uv_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_src_out_stride_y_50)
{
	test_vio_cfg(pym0_src_out_stride_y_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_src_out_stride_uv_50)
{
	test_vio_cfg(pym0_src_out_stride_uv_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_src_in_width_gt_input)
{
	test_vio_cfg(pym1_src_in_width_gt_input, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym1_src_in_height_gt_input)
{
	test_vio_cfg(pym1_src_in_height_gt_input, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym1_src_in_width_lt_input)
{
	test_vio_cfg(pym1_src_in_width_lt_input, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_src_in_height_lt_input)
{
	test_vio_cfg(pym1_src_in_height_lt_input, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_src_in_size_eq_input)
{
	test_vio_cfg(pym1_src_in_size_eq_input, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym1_src_region_width_gt_src_in)
{
	test_vio_cfg(pym1_src_region_width_gt_src_in, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_src_region_height_gt_src_in)
{
	test_vio_cfg(pym1_src_region_height_gt_src_in, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_src_region_width_lt_32)
{
	test_vio_cfg(pym1_src_region_width_lt_32, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_src_region_height_lt_32)
{
	test_vio_cfg(pym1_src_region_height_lt_32, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_src_region_size_eq_32_32)
{
	test_vio_cfg(pym1_src_region_size_eq_32_32, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym1_src_region_width_gt_src_in_begin)
{
	test_vio_cfg(pym1_src_region_width_gt_src_in_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_src_region_height_gt_src_in_begin)
{
	test_vio_cfg(pym1_src_region_height_gt_src_in_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_src_start_top__1)
{
	test_vio_cfg(pym1_src_start_top__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_src_start_left__1)
{
	test_vio_cfg(pym1_src_start_left__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_src_in_stride_y_50)
{
	test_vio_cfg(pym1_src_in_stride_y_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_src_in_stride_uv_50)
{
	test_vio_cfg(pym1_src_in_stride_uv_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_src_out_stride_y_50)
{
	test_vio_cfg(pym1_src_out_stride_y_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_src_out_stride_uv_50)
{
	test_vio_cfg(pym1_src_out_stride_uv_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_src_in_width_gt_input)
{
	test_vio_cfg(pym2_src_in_width_gt_input, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym2_src_in_height_gt_input)
{
	test_vio_cfg(pym2_src_in_height_gt_input, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym2_src_in_width_lt_input)
{
	test_vio_cfg(pym2_src_in_width_lt_input, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_src_in_height_lt_input)
{
	test_vio_cfg(pym2_src_in_height_lt_input, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_src_in_size_eq_input)
{
	test_vio_cfg(pym2_src_in_size_eq_input, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym2_src_region_width_gt_src_in)
{
	test_vio_cfg(pym2_src_region_width_gt_src_in, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_src_region_height_gt_src_in)
{
	test_vio_cfg(pym2_src_region_height_gt_src_in, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_src_region_width_lt_32)
{
	test_vio_cfg(pym2_src_region_width_lt_32, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_src_region_height_lt_32)
{
	test_vio_cfg(pym2_src_region_height_lt_32, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_src_region_size_eq_32_32)
{
	test_vio_cfg(pym2_src_region_size_eq_32_32, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym2_src_region_width_gt_src_in_begin)
{
	test_vio_cfg(pym2_src_region_width_gt_src_in_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_src_region_height_gt_src_in_begin)
{
	test_vio_cfg(pym2_src_region_height_gt_src_in_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_src_start_top__1)
{
	test_vio_cfg(pym2_src_start_top__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_src_start_left__1)
{
	test_vio_cfg(pym2_src_start_left__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_src_in_stride_y_50)
{
	test_vio_cfg(pym2_src_in_stride_y_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_src_in_stride_uv_50)
{
	test_vio_cfg(pym2_src_in_stride_uv_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_src_out_stride_y_50)
{
	test_vio_cfg(pym2_src_out_stride_y_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_src_out_stride_uv_50)
{
	test_vio_cfg(pym2_src_out_stride_uv_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_gs_out_gs_max_layer_en_gt_5)
{
	test_vio_cfg(pym0_gs_out_gs_max_layer_en_gt_5, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_gs_out_gs_max_layer_en_lt_0)
{
	test_vio_cfg(pym0_gs_out_gs_max_layer_en_lt_0, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_gs_out_gs_max_layer_en_eq_5)
{
	test_vio_cfg(pym0_gs_out_gs_max_layer_en_eq_5, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym0_gs_out_gs_max_layer_en_eq_0)
{
	test_vio_cfg(pym0_gs_out_gs_max_layer_en_eq_0, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_gs_out_gs_region_width_lt_32)
{
	test_vio_cfg(pym0_gs_out_gs_region_width_lt_32, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_gs_out_gs_region_height_lt_32)
{
	test_vio_cfg(pym0_gs_out_gs_region_height_lt_32, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_gs_out_gs_region_eq_32_32)
{
	test_vio_cfg(pym0_gs_out_gs_region_eq_32_32, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym0_gs_out_gs_region_width_gt_src_in_begin)
{
	test_vio_cfg(pym0_gs_out_gs_region_width_gt_src_in_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_gs_out_gs_region_height_gt_src_in_begin)
{
	test_vio_cfg(pym0_gs_out_gs_region_height_gt_src_in_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_gs_out_gs_region_eq_src_in)
{
	test_vio_cfg(pym0_gs_out_gs_region_eq_src_in, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_gs_out_gs_start_top__1)
{
	test_vio_cfg(pym0_gs_out_gs_start_top__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_gs_out_gs_start_left__1)
{
	test_vio_cfg(pym0_gs_out_gs_start_left__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_gs_out_gs_stride_y_50)
{
	test_vio_cfg(pym0_gs_out_gs_stride_y_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_gs_out_gs_stride_uv_50)
{
	test_vio_cfg(pym0_gs_out_gs_stride_uv_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_gs_out_gs_arr_size_lt_enable)
{
	test_vio_cfg(pym0_gs_out_gs_arr_size_lt_enable, HB_VIO_NO_ERR);
}

// TEST_F(test_hb_vio_cfg_pym, pym0_gs_out_gs_arr_size_gt_max){
// 	test_vio_cfg(pym0_gs_out_gs_arr_size_gt_max, HB_VIO_PYM_INVALID_CONFIG);
// }

TEST_F(test_hb_vio_cfg_pym, pym1_gs_out_gs_max_layer_en_gt_5)
{
	test_vio_cfg(pym1_gs_out_gs_max_layer_en_gt_5, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_gs_out_gs_max_layer_en_lt_0)
{
	test_vio_cfg(pym1_gs_out_gs_max_layer_en_lt_0, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_gs_out_gs_max_layer_en_eq_5)
{
	test_vio_cfg(pym1_gs_out_gs_max_layer_en_eq_5, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym1_gs_out_gs_max_layer_en_eq_0)
{
	test_vio_cfg(pym1_gs_out_gs_max_layer_en_eq_0, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_gs_out_gs_region_width_lt_32)
{
	test_vio_cfg(pym1_gs_out_gs_region_width_lt_32, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_gs_out_gs_region_height_lt_32)
{
	test_vio_cfg(pym1_gs_out_gs_region_height_lt_32, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_gs_out_gs_region_eq_32_32)
{
	test_vio_cfg(pym1_gs_out_gs_region_eq_32_32, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym1_gs_out_gs_region_width_gt_src_in_begin)
{
	test_vio_cfg(pym1_gs_out_gs_region_width_gt_src_in_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_gs_out_gs_region_height_gt_src_in_begin)
{
	test_vio_cfg(pym1_gs_out_gs_region_height_gt_src_in_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_gs_out_gs_region_eq_src_in)
{
	test_vio_cfg(pym1_gs_out_gs_region_eq_src_in, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_gs_out_gs_start_top__1)
{
	test_vio_cfg(pym1_gs_out_gs_start_top__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_gs_out_gs_start_left__1)
{
	test_vio_cfg(pym1_gs_out_gs_start_left__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_gs_out_gs_stride_y_50)
{
	test_vio_cfg(pym1_gs_out_gs_stride_y_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_gs_out_gs_stride_uv_50)
{
	test_vio_cfg(pym1_gs_out_gs_stride_uv_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_gs_out_gs_arr_size_lt_enable)
{
	test_vio_cfg(pym1_gs_out_gs_arr_size_lt_enable, HB_VIO_NO_ERR);
}

// TEST_F(test_hb_vio_cfg_pym, pym1_gs_out_gs_arr_size_gt_max){
// 	test_vio_cfg(pym1_gs_out_gs_arr_size_gt_max, HB_VIO_PYM_INVALID_CONFIG);
// }

TEST_F(test_hb_vio_cfg_pym, pym2_gs_out_gs_max_layer_en_gt_5)
{
	test_vio_cfg(pym2_gs_out_gs_max_layer_en_gt_5, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_gs_out_gs_max_layer_en_lt_0)
{
	test_vio_cfg(pym2_gs_out_gs_max_layer_en_lt_0, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_gs_out_gs_max_layer_en_eq_5)
{
	test_vio_cfg(pym2_gs_out_gs_max_layer_en_eq_5, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym2_gs_out_gs_max_layer_en_eq_0)
{
	test_vio_cfg(pym2_gs_out_gs_max_layer_en_eq_0, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_gs_out_gs_region_width_lt_32)
{
	test_vio_cfg(pym2_gs_out_gs_region_width_lt_32, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_gs_out_gs_region_height_lt_32)
{
	test_vio_cfg(pym2_gs_out_gs_region_height_lt_32, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_gs_out_gs_region_eq_32_32)
{
	test_vio_cfg(pym2_gs_out_gs_region_eq_32_32, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym2_gs_out_gs_region_width_gt_src_in_begin)
{
	test_vio_cfg(pym2_gs_out_gs_region_width_gt_src_in_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_gs_out_gs_region_height_gt_src_in_begin)
{
	test_vio_cfg(pym2_gs_out_gs_region_height_gt_src_in_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_gs_out_gs_region_eq_src_in)
{
	test_vio_cfg(pym2_gs_out_gs_region_eq_src_in, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_gs_out_gs_start_top__1)
{
	test_vio_cfg(pym2_gs_out_gs_start_top__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_gs_out_gs_start_left__1)
{
	test_vio_cfg(pym2_gs_out_gs_start_left__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_gs_out_gs_stride_y_50)
{
	test_vio_cfg(pym2_gs_out_gs_stride_y_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_gs_out_gs_stride_uv_50)
{
	test_vio_cfg(pym2_gs_out_gs_stride_uv_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_gs_out_gs_arr_size_lt_enable)
{
	test_vio_cfg(pym2_gs_out_gs_arr_size_lt_enable, HB_VIO_NO_ERR);
}

// TEST_F(test_hb_vio_cfg_pym, pym2_gs_out_gs_arr_size_gt_max){
// 	test_vio_cfg(pym2_gs_out_gs_arr_size_gt_max, HB_VIO_PYM_INVALID_CONFIG);
// }

TEST_F(test_hb_vio_cfg_pym, pym0_bl_out_bl_max_layer_en_gt_5)
{
	test_vio_cfg(pym0_bl_out_bl_max_layer_en_gt_5, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_bl_out_bl_max_layer_en_lt_0)
{
	test_vio_cfg(pym0_bl_out_bl_max_layer_en_lt_0, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_bl_out_bl_max_layer_en_eq_5)
{
	test_vio_cfg(pym0_bl_out_bl_max_layer_en_eq_5, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym0_bl_out_bl_max_layer_en_eq_0)
{
	test_vio_cfg(pym0_bl_out_bl_max_layer_en_eq_0, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_bl_out_bl_region_width_lt_32)
{
	test_vio_cfg(pym0_bl_out_bl_region_width_lt_32, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_bl_out_bl_region_height_lt_32)
{
	test_vio_cfg(pym0_bl_out_bl_region_height_lt_32, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_bl_out_bl_region_eq_32_32)
{
	test_vio_cfg(pym0_bl_out_bl_region_eq_32_32, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym0_bl_out_bl_region_width_gt_src_in_begin)
{
	test_vio_cfg(pym0_bl_out_bl_region_width_gt_src_in_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_bl_out_bl_region_height_gt_src_in_begin)
{
	test_vio_cfg(pym0_bl_out_bl_region_height_gt_src_in_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_bl_out_bl_region_eq_src_in)
{
	test_vio_cfg(pym0_bl_out_bl_region_eq_src_in, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_bl_out_bl_start_top__1)
{
	test_vio_cfg(pym0_bl_out_bl_start_top__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_bl_out_bl_start_left__1)
{
	test_vio_cfg(pym0_bl_out_bl_start_left__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_bl_out_bl_stride_y_50)
{
	test_vio_cfg(pym0_bl_out_bl_stride_y_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_bl_out_bl_stride_uv_50)
{
	test_vio_cfg(pym0_bl_out_bl_stride_uv_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_bl_out_bl_arr_size_lt_enable)
{
	test_vio_cfg(pym0_bl_out_bl_arr_size_lt_enable, HB_VIO_PYM_INVALID_CONFIG);
}

// TEST_F(test_hb_vio_cfg_pym, pym0_bl_out_bl_arr_size_gt_max){
// 	test_vio_cfg(pym0_bl_out_bl_arr_size_gt_max, HB_VIO_PYM_INVALID_CONFIG);
// }

TEST_F(test_hb_vio_cfg_pym, pym1_bl_out_bl_max_layer_en_gt_5)
{
	test_vio_cfg(pym1_bl_out_bl_max_layer_en_gt_5, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_bl_out_bl_max_layer_en_lt_0)
{
	test_vio_cfg(pym1_bl_out_bl_max_layer_en_lt_0, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_bl_out_bl_max_layer_en_eq_5)
{
	test_vio_cfg(pym1_bl_out_bl_max_layer_en_eq_5, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym1_bl_out_bl_max_layer_en_eq_0)
{
	test_vio_cfg(pym1_bl_out_bl_max_layer_en_eq_0, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_bl_out_bl_region_width_lt_32)
{
	test_vio_cfg(pym1_bl_out_bl_region_width_lt_32, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_bl_out_bl_region_height_lt_32)
{
	test_vio_cfg(pym1_bl_out_bl_region_height_lt_32, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_bl_out_bl_region_eq_32_32)
{
	test_vio_cfg(pym1_bl_out_bl_region_eq_32_32, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym1_bl_out_bl_region_width_gt_src_in_begin)
{
	test_vio_cfg(pym1_bl_out_bl_region_width_gt_src_in_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_bl_out_bl_region_height_gt_src_in_begin)
{
	test_vio_cfg(pym1_bl_out_bl_region_height_gt_src_in_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_bl_out_bl_region_eq_src_in)
{
	test_vio_cfg(pym1_bl_out_bl_region_eq_src_in, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_bl_out_bl_start_top__1)
{
	test_vio_cfg(pym1_bl_out_bl_start_top__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_bl_out_bl_start_left__1)
{
	test_vio_cfg(pym1_bl_out_bl_start_left__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_bl_out_bl_stride_y_50)
{
	test_vio_cfg(pym1_bl_out_bl_stride_y_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_bl_out_bl_stride_uv_50)
{
	test_vio_cfg(pym1_bl_out_bl_stride_uv_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_bl_out_bl_arr_size_lt_enable)
{
	test_vio_cfg(pym1_bl_out_bl_arr_size_lt_enable, HB_VIO_PYM_INVALID_CONFIG);
}

// TEST_F(test_hb_vio_cfg_pym, pym1_bl_out_bl_arr_size_gt_max){
// 	test_vio_cfg(pym1_bl_out_bl_arr_size_gt_max, HB_VIO_PYM_INVALID_CONFIG);
// }

//TEST_F(test_hb_vio_cfg_pym, pym2_bl_out_bl_max_layer_en_gt_5){
//test_vio_cfg(pym2_bl_out_bl_max_layer_en_gt_5, HB_VIO_PYM_INVALID_CONFIG);
//}

//TEST_F(test_hb_vio_cfg_pym, pym2_bl_out_bl_max_layer_en_lt_0){
//test_vio_cfg(pym2_bl_out_bl_max_layer_en_lt_0, HB_VIO_PYM_INVALID_CONFIG);
//}

//TEST_F(test_hb_vio_cfg_pym, pym2_bl_out_bl_max_layer_en_eq_5){
//test_vio_cfg(pym2_bl_out_bl_max_layer_en_eq_5, HB_VIO_NO_ERR);
//}

//TEST_F(test_hb_vio_cfg_pym, pym2_bl_out_bl_max_layer_en_eq_0){
//test_vio_cfg(pym2_bl_out_bl_max_layer_en_eq_0, HB_VIO_NO_ERR);
//}

//TEST_F(test_hb_vio_cfg_pym, pym2_bl_out_bl_region_width_lt_32){
//test_vio_cfg(pym2_bl_out_bl_region_width_lt_32, HB_VIO_PYM_INVALID_CONFIG);
//}

//TEST_F(test_hb_vio_cfg_pym, pym2_bl_out_bl_region_height_lt_32){
//test_vio_cfg(pym2_bl_out_bl_region_height_lt_32, HB_VIO_PYM_INVALID_CONFIG);
//}

//TEST_F(test_hb_vio_cfg_pym, pym2_bl_out_bl_region_eq_32_32){
//test_vio_cfg(pym2_bl_out_bl_region_eq_32_32, HB_VIO_NO_ERR);
//}

//TEST_F(test_hb_vio_cfg_pym, pym2_bl_out_bl_region_width_gt_src_in_begin){
//test_vio_cfg(pym2_bl_out_bl_region_width_gt_src_in_begin, HB_VIO_PYM_INVALID_CONFIG);
//}

//TEST_F(test_hb_vio_cfg_pym, pym2_bl_out_bl_region_height_gt_src_in_begin){
//test_vio_cfg(pym2_bl_out_bl_region_height_gt_src_in_begin, HB_VIO_PYM_INVALID_CONFIG);
//}

//TEST_F(test_hb_vio_cfg_pym, pym2_bl_out_bl_region_eq_src_in){
//test_vio_cfg(pym2_bl_out_bl_region_eq_src_in, HB_VIO_NO_ERR);
//}

//TEST_F(test_hb_vio_cfg_pym, pym2_bl_out_bl_start_top__1){
//test_vio_cfg(pym2_bl_out_bl_start_top__1, HB_VIO_PYM_INVALID_CONFIG);
//}

//TEST_F(test_hb_vio_cfg_pym, pym2_bl_out_bl_start_left__1){
//test_vio_cfg(pym2_bl_out_bl_start_left__1, HB_VIO_PYM_INVALID_CONFIG);
//}

//TEST_F(test_hb_vio_cfg_pym, pym2_bl_out_bl_stride_y_50){
//test_vio_cfg(pym2_bl_out_bl_stride_y_50, HB_VIO_PYM_INVALID_CONFIG);
//}

//TEST_F(test_hb_vio_cfg_pym, pym2_bl_out_bl_stride_uv_50){
//test_vio_cfg(pym2_bl_out_bl_stride_uv_50, HB_VIO_PYM_INVALID_CONFIG);
//}

//TEST_F(test_hb_vio_cfg_pym, pym2_bl_out_bl_arr_size_lt_enable){
//test_vio_cfg(pym2_bl_out_bl_arr_size_lt_enable, HB_VIO_PYM_INVALID_CONFIG);
//}

// TEST_F(test_hb_vio_cfg_pym, pym2_bl_out_bl_arr_size_gt_max){
// 	test_vio_cfg(pym2_bl_out_bl_arr_size_gt_max, HB_VIO_PYM_INVALID_CONFIG);
// }

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_sel__1)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_sel__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_sel_3)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_sel_3, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_sel_0)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_sel_0, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_sel_1)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_sel_1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_sel_2)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_sel_2, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_sel_0_ds_roi_layer_val)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_sel_0_ds_roi_layer_val, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_sel_1_ds_roi_layer_bl_max)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_sel_1_ds_roi_layer_bl_max, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_sel_2_ds_roi_layer_gs_max)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_sel_2_ds_roi_layer_gs_max, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_layer__1)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_layer__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_region_width_31)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_region_width_31, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_region_height_31)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_region_height_31, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_region_size_eq_32_32)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_region_size_eq_32_32, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_region_width_gt_ds_roi_begin)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_region_width_gt_ds_roi_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_region_height_gt_ds_roi_begin)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_region_height_gt_ds_roi_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_start_top__1)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_start_top__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_start_left__1)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_start_left__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_stride_y_50)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_stride_y_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_stride_uv_50)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_stride_uv_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_out_width_gt_ds_roi_region_width)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_out_width_gt_ds_roi_region_width, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_out_height_gt_ds_roi_region_height)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_out_height_gt_ds_roi_region_height, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_out_eq_ds_roi_region)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_out_eq_ds_roi_region, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_out_ds_des_lt_32_32)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_out_ds_des_lt_32_32, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_out_ds_width_times_lt_1_2)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_out_ds_width_times_lt_1_2, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_out_ds_height_times_lt_1_2)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_out_ds_height_times_lt_1_2, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_sel_gs_but_gs_disable)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_sel_gs_but_gs_disable, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_sel_bl_but_bl_disable)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_sel_bl_but_bl_disable, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_ds_roi_sel_src_but_src_disable)
{
	test_vio_cfg(pym0_ds_roi_ds_roi_sel_src_but_src_disable, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym0_ds_roi_enable_but_no_input_enable)
{
	test_vio_cfg(pym0_ds_roi_enable_but_no_input_enable, HB_VIO_PYM_ALLOC_BUF_FAIL);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_sel__1)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_sel__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_sel_3)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_sel_3, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_sel_0)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_sel_0, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_sel_1)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_sel_1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_sel_2)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_sel_2, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_sel_0_ds_roi_layer_val)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_sel_0_ds_roi_layer_val, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_sel_1_ds_roi_layer_bl_max)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_sel_1_ds_roi_layer_bl_max, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_sel_2_ds_roi_layer_gs_max)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_sel_2_ds_roi_layer_gs_max, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_layer__1)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_layer__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_region_width_31)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_region_width_31, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_region_height_31)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_region_height_31, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_region_size_eq_32_32)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_region_size_eq_32_32, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_region_width_gt_ds_roi_begin)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_region_width_gt_ds_roi_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_region_height_gt_ds_roi_begin)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_region_height_gt_ds_roi_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_start_top__1)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_start_top__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_start_left__1)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_start_left__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_stride_y_50)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_stride_y_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_stride_uv_50)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_stride_uv_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_out_width_gt_ds_roi_region_width)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_out_width_gt_ds_roi_region_width, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_out_height_gt_ds_roi_region_height)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_out_height_gt_ds_roi_region_height, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_out_eq_ds_roi_region)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_out_eq_ds_roi_region, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_out_ds_des_lt_32_32)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_out_ds_des_lt_32_32, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_out_ds_width_times_lt_1_2)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_out_ds_width_times_lt_1_2, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_out_ds_height_times_lt_1_2)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_out_ds_height_times_lt_1_2, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_sel_gs_but_gs_disable)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_sel_gs_but_gs_disable, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_sel_bl_but_bl_disable)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_sel_bl_but_bl_disable, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_ds_roi_sel_src_but_src_disable)
{
	test_vio_cfg(pym1_ds_roi_ds_roi_sel_src_but_src_disable, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym1_ds_roi_enable_but_no_input_enable)
{
	test_vio_cfg(pym1_ds_roi_enable_but_no_input_enable, HB_VIO_PYM_ALLOC_BUF_FAIL);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_sel__1)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_sel__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_sel_3)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_sel_3, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_sel_0)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_sel_0, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_sel_1)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_sel_1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_sel_2)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_sel_2, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_sel_0_ds_roi_layer_val)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_sel_0_ds_roi_layer_val, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_sel_1_ds_roi_layer_bl_max)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_sel_1_ds_roi_layer_bl_max, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_sel_2_ds_roi_layer_gs_max)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_sel_2_ds_roi_layer_gs_max, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_layer__1)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_layer__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_region_width_31)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_region_width_31, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_region_height_31)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_region_height_31, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_region_size_eq_32_32)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_region_size_eq_32_32, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_region_width_gt_ds_roi_begin)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_region_width_gt_ds_roi_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_region_height_gt_ds_roi_begin)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_region_height_gt_ds_roi_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_start_top__1)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_start_top__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_start_left__1)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_start_left__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_stride_y_50)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_stride_y_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_stride_uv_50)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_stride_uv_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_out_width_gt_ds_roi_region_width)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_out_width_gt_ds_roi_region_width, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_out_height_gt_ds_roi_region_height)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_out_height_gt_ds_roi_region_height, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_out_eq_ds_roi_region)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_out_eq_ds_roi_region, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_out_ds_des_lt_32_32)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_out_ds_des_lt_32_32, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_out_ds_width_times_lt_1_2)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_out_ds_width_times_lt_1_2, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_out_ds_height_times_lt_1_2)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_out_ds_height_times_lt_1_2, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_sel_gs_but_gs_disable)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_sel_gs_but_gs_disable, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_sel_bl_but_bl_disable)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_sel_bl_but_bl_disable, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_ds_roi_sel_src_but_src_disable)
{
	test_vio_cfg(pym2_ds_roi_ds_roi_sel_src_but_src_disable, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym2_ds_roi_enable_but_no_input_enable)
{
	test_vio_cfg(pym2_ds_roi_enable_but_no_input_enable, HB_VIO_PYM_ALLOC_BUF_FAIL);
}

TEST_F(test_hb_vio_cfg_pym, pym2_pym_mode_online_1)
{
	test_vio_cfg(pym2_pym_mode_online_1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_pym_mode_online_4)
{
	test_vio_cfg(pym2_pym_mode_online_4, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_us_roi_us_roi_region_width_31)
{
	test_vio_cfg(pym0_us_roi_us_roi_region_width_31, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_us_roi_us_roi_region_height_31)
{
	test_vio_cfg(pym0_us_roi_us_roi_region_height_31, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_us_roi_us_roi_region_width_gt_us_roi_begin)
{
	test_vio_cfg(pym0_us_roi_us_roi_region_width_gt_us_roi_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_us_roi_us_roi_region_height_gt_us_roi_begin)
{
	test_vio_cfg(pym0_us_roi_us_roi_region_height_gt_us_roi_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_us_roi_us_roi_start_left__1)
{
	test_vio_cfg(pym0_us_roi_us_roi_start_left__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_us_roi_us_roi_start_top__1)
{
	test_vio_cfg(pym0_us_roi_us_roi_start_top__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_us_roi_us_roi_stride_y_50)
{
	test_vio_cfg(pym0_us_roi_us_roi_stride_y_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_us_roi_us_roi_stride_uv_50)
{
	test_vio_cfg(pym0_us_roi_us_roi_stride_uv_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_us_roi_us_roi_out_width_lt_us_roi_region_width)
{
	test_vio_cfg(pym0_us_roi_us_roi_out_width_lt_us_roi_region_width, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_us_roi_us_roi_out_height_lt_us_roi_region_height)
{
	test_vio_cfg(pym0_us_roi_us_roi_out_height_lt_us_roi_region_height, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_us_roi_us_roi_out_width_eq_us_roi_region_width)
{
	test_vio_cfg(pym0_us_roi_us_roi_out_width_eq_us_roi_region_width, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym0_us_roi_us_roi_out_height_eq_us_roi_region_height)
{
	test_vio_cfg(pym0_us_roi_us_roi_out_height_eq_us_roi_region_height, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym0_us_roi_us_roi_out_width_eq_us_roi_region_width_mul_4)
{
	test_vio_cfg(pym0_us_roi_us_roi_out_width_eq_us_roi_region_width_mul_4, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym0_us_roi_us_roi_out_height_eq_us_roi_region_height_mul_4)
{
	test_vio_cfg(pym0_us_roi_us_roi_out_height_eq_us_roi_region_height_mul_4, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym0_us_roi_us_roi_out_width_gt_us_roi_region_width_mul_4)
{
	test_vio_cfg(pym0_us_roi_us_roi_out_width_gt_us_roi_region_width_mul_4, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_us_roi_us_roi_out_height_gt_us_roi_region_height_mul_4)
{
	test_vio_cfg(pym0_us_roi_us_roi_out_height_gt_us_roi_region_height_mul_4, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_us_roi_us_roi_out_width_gt_4096)
{
	test_vio_cfg(pym0_us_roi_us_roi_out_width_gt_4096, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_us_roi_us_roi_out_height_gt_4096)
{
	test_vio_cfg(pym0_us_roi_us_roi_out_height_gt_4096, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_output_buf_num_0)
{
	test_vio_cfg(pym0_output_buf_num_0, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym0_output_buf_num_100)
{
	test_vio_cfg(pym0_output_buf_num_100, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_us_roi_us_roi_region_width_31)
{
	test_vio_cfg(pym1_us_roi_us_roi_region_width_31, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_us_roi_us_roi_region_height_31)
{
	test_vio_cfg(pym1_us_roi_us_roi_region_height_31, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_us_roi_us_roi_region_width_gt_us_roi_begin)
{
	test_vio_cfg(pym1_us_roi_us_roi_region_width_gt_us_roi_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_us_roi_us_roi_region_height_gt_us_roi_begin)
{
	test_vio_cfg(pym1_us_roi_us_roi_region_height_gt_us_roi_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_us_roi_us_roi_start_left__1)
{
	test_vio_cfg(pym1_us_roi_us_roi_start_left__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_us_roi_us_roi_start_top__1)
{
	test_vio_cfg(pym1_us_roi_us_roi_start_top__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_us_roi_us_roi_stride_y_50)
{
	test_vio_cfg(pym1_us_roi_us_roi_stride_y_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_us_roi_us_roi_stride_uv_50)
{
	test_vio_cfg(pym1_us_roi_us_roi_stride_uv_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_us_roi_us_roi_out_width_lt_us_roi_region_width)
{
	test_vio_cfg(pym1_us_roi_us_roi_out_width_lt_us_roi_region_width, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_us_roi_us_roi_out_height_lt_us_roi_region_height)
{
	test_vio_cfg(pym1_us_roi_us_roi_out_height_lt_us_roi_region_height, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_us_roi_us_roi_out_width_eq_us_roi_region_width)
{
	test_vio_cfg(pym1_us_roi_us_roi_out_width_eq_us_roi_region_width, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym1_us_roi_us_roi_out_height_eq_us_roi_region_height)
{
	test_vio_cfg(pym1_us_roi_us_roi_out_height_eq_us_roi_region_height, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym1_us_roi_us_roi_out_width_eq_us_roi_region_width_mul_4)
{
	test_vio_cfg(pym1_us_roi_us_roi_out_width_eq_us_roi_region_width_mul_4, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym1_us_roi_us_roi_out_height_eq_us_roi_region_height_mul_4)
{
	test_vio_cfg(pym1_us_roi_us_roi_out_height_eq_us_roi_region_height_mul_4, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym1_us_roi_us_roi_out_width_gt_us_roi_region_width_mul_4)
{
	test_vio_cfg(pym1_us_roi_us_roi_out_width_gt_us_roi_region_width_mul_4, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_us_roi_us_roi_out_height_gt_us_roi_region_height_mul_4)
{
	test_vio_cfg(pym1_us_roi_us_roi_out_height_gt_us_roi_region_height_mul_4, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_us_roi_us_roi_out_width_gt_4096)
{
	test_vio_cfg(pym1_us_roi_us_roi_out_width_gt_4096, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_us_roi_us_roi_out_height_gt_4096)
{
	test_vio_cfg(pym1_us_roi_us_roi_out_height_gt_4096, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_output_buf_num_0)
{
	test_vio_cfg(pym1_output_buf_num_0, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym1_output_buf_num_100)
{
	test_vio_cfg(pym1_output_buf_num_100, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_us_roi_us_roi_region_width_31)
{
	test_vio_cfg(pym2_us_roi_us_roi_region_width_31, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_us_roi_us_roi_region_height_31)
{
	test_vio_cfg(pym2_us_roi_us_roi_region_height_31, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_us_roi_us_roi_region_width_gt_us_roi_begin)
{
	test_vio_cfg(pym2_us_roi_us_roi_region_width_gt_us_roi_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_us_roi_us_roi_region_height_gt_us_roi_begin)
{
	test_vio_cfg(pym2_us_roi_us_roi_region_height_gt_us_roi_begin, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_us_roi_us_roi_start_left__1)
{
	test_vio_cfg(pym2_us_roi_us_roi_start_left__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_us_roi_us_roi_start_top__1)
{
	test_vio_cfg(pym2_us_roi_us_roi_start_top__1, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_us_roi_us_roi_stride_y_50)
{
	test_vio_cfg(pym2_us_roi_us_roi_stride_y_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_us_roi_us_roi_stride_uv_50)
{
	test_vio_cfg(pym2_us_roi_us_roi_stride_uv_50, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_us_roi_us_roi_out_width_lt_us_roi_region_width)
{
	test_vio_cfg(pym2_us_roi_us_roi_out_width_lt_us_roi_region_width, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_us_roi_us_roi_out_height_lt_us_roi_region_height)
{
	test_vio_cfg(pym2_us_roi_us_roi_out_height_lt_us_roi_region_height, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_us_roi_us_roi_out_width_eq_us_roi_region_width)
{
	test_vio_cfg(pym2_us_roi_us_roi_out_width_eq_us_roi_region_width, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym2_us_roi_us_roi_out_height_eq_us_roi_region_height)
{
	test_vio_cfg(pym2_us_roi_us_roi_out_height_eq_us_roi_region_height, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym2_us_roi_us_roi_out_width_eq_us_roi_region_width_mul_4)
{
	test_vio_cfg(pym2_us_roi_us_roi_out_width_eq_us_roi_region_width_mul_4, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym2_us_roi_us_roi_out_height_eq_us_roi_region_height_mul_4)
{
	test_vio_cfg(pym2_us_roi_us_roi_out_height_eq_us_roi_region_height_mul_4, HB_VIO_NO_ERR);
}

TEST_F(test_hb_vio_cfg_pym, pym2_us_roi_us_roi_out_width_gt_us_roi_region_width_mul_4)
{
	test_vio_cfg(pym2_us_roi_us_roi_out_width_gt_us_roi_region_width_mul_4, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_us_roi_us_roi_out_height_gt_us_roi_region_height_mul_4)
{
	test_vio_cfg(pym2_us_roi_us_roi_out_height_gt_us_roi_region_height_mul_4, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_us_roi_us_roi_out_width_gt_4096)
{
	test_vio_cfg(pym2_us_roi_us_roi_out_width_gt_4096, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_us_roi_us_roi_out_height_gt_4096)
{
	test_vio_cfg(pym2_us_roi_us_roi_out_height_gt_4096, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_output_buf_num_0)
{
	test_vio_cfg(pym2_output_buf_num_0, HB_VIO_PYM_INVALID_CONFIG);
}

TEST_F(test_hb_vio_cfg_pym, pym2_output_buf_num_100)
{
	test_vio_cfg(pym2_output_buf_num_100, HB_VIO_PYM_INVALID_CONFIG);
}

}
}
}