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
class param_test_hb_vio_misc : public ::testing::Test {
    protected:
	param_test_hb_vio_misc()
	{
		// You can do set-up work for each test here.
	}
	~param_test_hb_vio_misc()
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

// Tests that the param_test_hb_vio_misc
TEST_F(param_test_hb_vio_misc, api_ynr_link_mode_is_0)
{
	test_api_func_case("param_test_hb_vio_misc, api_ynr_link_mode_is_0");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_ynr_link_mode_is_1)
{
	test_api_func_case("param_test_hb_vio_misc, api_ynr_link_mode_is_1");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_ynr_link_mode_is_2)
{
	test_api_func_case("param_test_hb_vio_misc, api_ynr_link_mode_is_2");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_ynr_link_mode_is_3)
{
	test_api_func_case("param_test_hb_vio_misc, api_ynr_link_mode_is_3");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_ynr_sched_mode_is_2_link_mode_is_0)
{
	test_api_func_case("param_test_hb_vio_misc, api_ynr_sched_mode_is_2_link_mode_is_0");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_ynr_sched_mode_is_0_link_mode_is_2)
{
	test_api_func_case("param_test_hb_vio_misc, api_ynr_sched_mode_is_0_link_mode_is_2");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_ynr_bind_vin_link_mode_is_1)
{
	test_api_func_case("param_test_hb_vio_misc, api_ynr_bind_vin_link_mode_is_1");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_ynr_link_mode_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_ynr_link_mode_is_negative");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_ynr_link_mode_is_100)
{
	test_api_func_case("param_test_hb_vio_misc, api_ynr_link_mode_is_100");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_ynr_ch_img_width_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_ynr_ch_img_width_is_negative");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_ynr_ch_img_width_is_0)
{
	test_api_func_case("param_test_hb_vio_misc, api_ynr_ch_img_width_is_0");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_ynr_ch_img_width_is_4)
{
	test_api_func_case("param_test_hb_vio_misc, api_ynr_ch_img_width_is_4");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_ynr_ch_img_width_is_4098)
{
	test_api_func_case("param_test_hb_vio_misc, api_ynr_ch_img_width_is_4098");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_ynr_ch_img_width_is_odd)
{
	test_api_func_case("param_test_hb_vio_misc, api_ynr_ch_img_width_is_odd");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_ynr_ch_img_height_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_ynr_ch_img_height_is_negative");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_ynr_ch_img_height_is_0)
{
	test_api_func_case("param_test_hb_vio_misc, api_ynr_ch_img_height_is_0");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_ynr_ch_img_height_is_4)
{
	test_api_func_case("param_test_hb_vio_misc, api_ynr_ch_img_height_is_4");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_ynr_ch_img_height_is_4098)
{
	test_api_func_case("param_test_hb_vio_misc, api_ynr_ch_img_height_is_4098");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_ynr_ch_img_height_is_odd)
{
	test_api_func_case("param_test_hb_vio_misc, api_ynr_ch_img_height_is_odd");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_output_buf_num_is_0)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_output_buf_num_is_0");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_output_buf_num_is_100)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_output_buf_num_is_100");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_hw_id_is_2)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_hw_id_is_2");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_VNODE_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_hw_id_is_4)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_hw_id_is_4");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_hw_id_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_hw_id_is_negative");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_mode_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_mode_is_negative");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_mode_is_5)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_mode_is_5");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_mode_is_4_isp_sched_mode_is_0)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_mode_is_4_isp_sched_mode_is_0");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_mode_is_3_isp_sched_mode_is_1)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_mode_is_3_isp_sched_mode_is_1");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_mode_is_0_isp_sched_mode_is_2)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_mode_is_0_isp_sched_mode_is_2");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_layer_num_trans_next_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_layer_num_trans_next_is_negative");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_layer_num_trans_next_is_100)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_layer_num_trans_next_is_100");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_layer_num_trans_next_is_3_but_ds_is_only_1)  
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_layer_num_trans_next_is_3_but_ds_is_only_1");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_src_in_width_is_greater_than_real)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_src_in_width_is_greater_than_real");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_src_in_height_is_greater_than_real)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_src_in_height_is_greater_than_real");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_src_in_width_is_smaller_than_real)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_src_in_width_is_smaller_than_real");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_src_in_height_is_smaller_than_real)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_src_in_height_is_smaller_than_real");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_src_size_is_real)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_src_size_is_real");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_src_in_stride_y_is_not_16bit_aligned)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_src_in_stride_y_is_not_16bit_aligned");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_src_in_stride_uv_is_not_16bit_aligned)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_src_in_stride_uv_is_not_16bit_aligned");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_bl_max_layer_en_is_greater_than_5)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_bl_max_layer_en_is_greater_than_5");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_bl_max_layer_en_is_less_than_0)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_bl_max_layer_en_is_less_than_0");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_bl_max_layer_en_is_5)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_bl_max_layer_en_is_5");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_bl_max_layer_en_is_0)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_bl_max_layer_en_is_0");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_ds_roi_layer_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_bl_max_layer_en_is_5");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_ds_roi_sel_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_ds_roi_sel_is_negative");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_ds_roi_sel_is_2)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_ds_roi_sel_is_2");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_ds_roi_sel_is_0)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_ds_roi_sel_is_0");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_ds_roi_sel_is_1)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_ds_roi_sel_is_1");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_ds_roi_sel_is_0_ds_roi_layer_is_1)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_ds_roi_sel_is_0_ds_roi_layer_is_1");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_ds_bl_without_enable)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_ds_bl_without_enable");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_ds_roi_start_top_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_ds_roi_start_top_is_negative");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_ds_roi_start_left_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_ds_roi_start_left_is_negative");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_ds_roi_region_width_is_less_than_32)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_ds_roi_region_width_is_less_than_32");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_ds_roi_region_height_is_less_than_32)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_ds_roi_region_height_is_less_than_32");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_ds_roi_region_size_is_32x32)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_ds_roi_region_size_is_32x32");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_crop_start_is_half_of_base_and_width_is_greater_than_base)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_crop_start_is_half_of_base_and_width_is_greater_than_base");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_crop_start_is_half_of_base_and_height_is_greater_than_base)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_crop_start_is_half_of_base_and_height_is_greater_than_base");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_ds_roi_stride_y_is_not_16bit_aligned)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_ds_roi_stride_y_is_not_16bit_aligned");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_ds_roi_stride_uv_is_not_16bit_aligned)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_ds_roi_stride_uv_is_not_16bit_aligned");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_ds_roi_out_width_is_greater_than_ds_roi_region_width)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_ds_roi_out_width_is_greater_than_ds_roi_region_width");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_ds_roi_out_height_is_greater_than_ds_roi_region_height)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_ds_roi_out_height_is_greater_than_ds_roi_region_height");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_ds_roi_out_size_is_equal_to_ds_roi_region_size)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_ds_roi_out_height_is_greater_than_ds_roi_region_height");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_ds_roi_out_size_is_smaller_than_32x32)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_ds_roi_out_size_is_smaller_than_32x32");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_ds_roi_out_width_is_smaller_than_supported_reduction_ratio)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_ds_roi_out_width_is_smaller_than_supported_reduction_ratio");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym0_ds_roi_out_height_is_smaller_than_supported_reduction_ratio)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym0_ds_roi_out_height_is_smaller_than_supported_reduction_ratio");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_src_in_width_is_greater_than_real)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_src_in_width_is_greater_than_real");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_src_in_height_is_greater_than_real)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_src_in_height_is_greater_than_real");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_src_in_width_is_smaller_than_real)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_src_in_width_is_smaller_than_real");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_src_in_height_is_smaller_than_real)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_src_in_height_is_smaller_than_real");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_src_size_is_real)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_src_size_is_real");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_src_in_stride_y_is_not_16bit_aligned)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_src_in_stride_y_is_not_16bit_aligned");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_src_in_stride_uv_is_not_16bit_aligned)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_src_in_stride_uv_is_not_16bit_aligned");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_bl_max_layer_en_is_greater_than_5)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_bl_max_layer_en_is_greater_than_5");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_bl_max_layer_en_is_less_than_0)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_bl_max_layer_en_is_less_than_0");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_bl_max_layer_en_is_5)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_bl_max_layer_en_is_5");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_bl_max_layer_en_is_0)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_bl_max_layer_en_is_0");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_ds_roi_layer_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_bl_max_layer_en_is_5");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_ds_roi_sel_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_ds_roi_sel_is_negative");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_ds_roi_sel_is_2)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_ds_roi_sel_is_2");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_ds_roi_sel_is_0)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_ds_roi_sel_is_0");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_ds_roi_sel_is_1)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_ds_roi_sel_is_1");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_ds_roi_sel_is_0_ds_roi_layer_is_1)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_ds_roi_sel_is_0_ds_roi_layer_is_1");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_ds_bl_without_enable)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_ds_bl_without_enable");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_ds_roi_start_top_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_ds_roi_start_top_is_negative");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_ds_roi_start_left_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_ds_roi_start_left_is_negative");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_ds_roi_region_width_is_less_than_32)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_ds_roi_region_width_is_less_than_32");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_ds_roi_region_height_is_less_than_32)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_ds_roi_region_height_is_less_than_32");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_ds_roi_region_size_is_32x32)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_ds_roi_region_size_is_32x32");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_crop_start_is_half_of_base_and_width_is_greater_than_base)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_crop_start_is_half_of_base_and_width_is_greater_than_base");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_crop_start_is_half_of_base_and_height_is_greater_than_base)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_crop_start_is_half_of_base_and_height_is_greater_than_base");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_ds_roi_stride_y_is_not_16bit_aligned)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_ds_roi_stride_y_is_not_16bit_aligned");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_ds_roi_stride_uv_is_not_16bit_aligned)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_ds_roi_stride_uv_is_not_16bit_aligned");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_ds_roi_out_width_is_greater_than_ds_roi_region_width)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_ds_roi_out_width_is_greater_than_ds_roi_region_width");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_ds_roi_out_height_is_greater_than_ds_roi_region_height)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_ds_roi_out_height_is_greater_than_ds_roi_region_height");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_ds_roi_out_size_is_equal_to_ds_roi_region_size)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_ds_roi_out_height_is_greater_than_ds_roi_region_height");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_ds_roi_out_size_is_smaller_than_32x32)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_ds_roi_out_size_is_smaller_than_32x32");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_ds_roi_out_width_is_smaller_than_supported_reduction_ratio)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_ds_roi_out_width_is_smaller_than_supported_reduction_ratio");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym1_ds_roi_out_height_is_smaller_than_supported_reduction_ratio)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym1_ds_roi_out_height_is_smaller_than_supported_reduction_ratio");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_src_in_width_is_greater_than_real)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_src_in_width_is_greater_than_real");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_src_in_height_is_greater_than_real)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_src_in_height_is_greater_than_real");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_src_in_width_is_smaller_than_real)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_src_in_width_is_smaller_than_real");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_src_in_height_is_smaller_than_real)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_src_in_height_is_smaller_than_real");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_src_size_is_real)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_src_size_is_real");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_src_in_stride_y_is_not_16bit_aligned)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_src_in_stride_y_is_not_16bit_aligned");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_src_in_stride_uv_is_not_16bit_aligned)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_src_in_stride_uv_is_not_16bit_aligned");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_bl_max_layer_en_is_greater_than_5)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_bl_max_layer_en_is_greater_than_5");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_bl_max_layer_en_is_less_than_0)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_bl_max_layer_en_is_less_than_0");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_bl_max_layer_en_is_5)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_bl_max_layer_en_is_5");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_bl_max_layer_en_is_0)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_bl_max_layer_en_is_0");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_ds_roi_layer_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_bl_max_layer_en_is_5");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_ds_roi_sel_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_ds_roi_sel_is_negative");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_ds_roi_sel_is_2)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_ds_roi_sel_is_2");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_ds_roi_sel_is_0)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_ds_roi_sel_is_0");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_ds_roi_sel_is_1)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_ds_roi_sel_is_1");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_ds_roi_sel_is_0_ds_roi_layer_is_1)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_ds_roi_sel_is_0_ds_roi_layer_is_1");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_ds_bl_without_enable)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_ds_bl_without_enable");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_ds_roi_start_top_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_ds_roi_start_top_is_negative");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_ds_roi_start_left_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_ds_roi_start_left_is_negative");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_ds_roi_region_width_is_less_than_32)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_ds_roi_region_width_is_less_than_32");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_ds_roi_region_height_is_less_than_32)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_ds_roi_region_height_is_less_than_32");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_ds_roi_region_size_is_32x32)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_ds_roi_region_size_is_32x32");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_crop_start_is_half_of_base_and_width_is_greater_than_base)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_crop_start_is_half_of_base_and_width_is_greater_than_base");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_crop_start_is_half_of_base_and_height_is_greater_than_base)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_crop_start_is_half_of_base_and_height_is_greater_than_base");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_ds_roi_stride_y_is_not_16bit_aligned)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_ds_roi_stride_y_is_not_16bit_aligned");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_ds_roi_stride_uv_is_not_16bit_aligned)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_ds_roi_stride_uv_is_not_16bit_aligned");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_ds_roi_out_width_is_greater_than_ds_roi_region_width)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_ds_roi_out_width_is_greater_than_ds_roi_region_width");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_ds_roi_out_height_is_greater_than_ds_roi_region_height)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_ds_roi_out_height_is_greater_than_ds_roi_region_height");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_ds_roi_out_size_is_equal_to_ds_roi_region_size)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_ds_roi_out_height_is_greater_than_ds_roi_region_height");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_ds_roi_out_size_is_smaller_than_32x32)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_ds_roi_out_size_is_smaller_than_32x32");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_ds_roi_out_width_is_smaller_than_supported_reduction_ratio)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_ds_roi_out_width_is_smaller_than_supported_reduction_ratio");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_pym4_ds_roi_out_height_is_smaller_than_supported_reduction_ratio)
{
	test_api_func_case("param_test_hb_vio_misc, api_pym4_ds_roi_out_height_is_smaller_than_supported_reduction_ratio");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_PYM_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_input_width_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_input_width_is_negative");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_GDC_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_input_width_is_80)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_input_width_is_80");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_GDC_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_input_width_is_4096)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_input_width_is_4096");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_GDC_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_input_width_is_odd)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_input_width_is_odd");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_GDC_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_input_height_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_input_height_is_negative");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_GDC_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_input_height_is_80)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_input_height_is_80");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_GDC_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_input_width_is_2160_input_height_is_3840)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_input_width_is_2160_input_height_is_3840");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_input_width_is_3840_input_height_is_3840)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_input_width_is_3840_input_height_is_3840");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_GDC_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_input_height_is_odd)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_input_height_is_odd");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_GDC_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_output_width_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_output_width_is_negative");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_GDC_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_output_width_is_0)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_output_width_is_0");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_GDC_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_output_width_is_4096)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_output_width_is_4096");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_GDC_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_output_width_is_odd)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_output_width_is_odd");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_GDC_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_output_height_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_output_height_is_negative");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_GDC_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_output_height_is_0)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_output_height_is_0");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_GDC_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_output_width_is_2160_output_height_is_3840)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_output_height_is_2160_output_height_is_3840");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}


TEST_F(param_test_hb_vio_misc, api_gdc_output_width_is_3840_output_height_is_3840)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_output_height_is_3840_output_height_is_3840");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_GDC_INVALID_CONFIG);
	hb_vio_deinit();
}


TEST_F(param_test_hb_vio_misc, api_gdc_output_height_is_odd)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_output_height_is_odd");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_GDC_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_buf_num_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_buf_num_is_negative");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_GDC_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_buf_num_is_0)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_buf_num_is_0");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_buf_num_is_33)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_buf_num_is_33");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_GDC_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_fb_buf_num_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_fb_buf_num_is_negative");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_GDC_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_fb_buf_num_is_0)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_fb_buf_num_is_0");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_gdc_fb_buf_num_is_33)
{
	test_api_func_case("param_test_hb_vio_misc, api_gdc_fb_buf_num_is_33");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_GDC_INVALID_CONFIG);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_wrong_isp_vin)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_wrong_isp_vin");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_wrong_pym_vin)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_wrong_pym_vin");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_wrong_pym_isp)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_wrong_pym_isp");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_wrong_ynr_vin)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_wrong_ynr_vin");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_wrong_ynr_isp)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_wrong_ynr_isp");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_wrong_ynr_gdc)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_wrong_ynr_gdc");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_wrong_gdc_isp)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_wrong_gdc_isp");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_wrong_gdc_vin)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_wrong_gdc_vin");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_wrong_gdc_ynr)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_wrong_gdc_ynr");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_vin_isp_without_vin_node)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_vin_isp_without_vin_node");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_vin_isp_without_isp_node)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_vin_isp_without_isp_node");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_isp_ynr_without_ynr_node)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_isp_ynr_without_ynr_node");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_isp_pym_without_pym_node)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_isp_pym_without_pym_node");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_nonexist_source_node)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_nonexist_source_node");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_nonexist_destination_node)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_nonexist_destination_node");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_nonexist_source_isp_node2)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_nonexist_source_isp_node2");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_nonexist_source_pym_node2)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_nonexist_source_pym_node2");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_nonexist_destination_isp_node2)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_nonexist_destination_isp_node2");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_nonexist_destination_pym_node2)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_nonexist_destination_pym_node2");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_isp_pym_and_src_out_channel_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_isp_pym_and_src_out_channel_is_negative");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_isp_pym_and_src_out_channel_is_100)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_isp_pym_and_src_out_channel_is_100");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_isp_pym_and_dst_input_channel_is_negative)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_isp_pym_and_dst_input_channel_is_negative");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_bind_isp_pym_and_dst_input_channel_is_100)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_bind_isp_pym_and_dst_input_channel_is_100");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_isp_ddr_pym_and_mode_is_passthru)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_isp_ddr_pym_and_mode_is_passthru");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_cim_online_bind_pym_and_isp)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_cim_online_bind_pym_and_isp");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_cim_online_bind_wrongly)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_cim_online_bind_wrongly");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_cim_offline_bind_pym_and_isp)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_cim_offline_bind_pym_and_isp");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_cim_offline_bind_cim)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_cim_offline_bind_cim");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_isp_online_bind_ynr_and_pym)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_isp_online_bind_ynr_and_pym");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_isp_online_bind_wrongly)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_isp_online_bind_wrongly");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_isp_offline_bind_pym_and_gdc)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_isp_offline_bind_pym_and_gdc");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_isp_offline_bind_isp_and_cim)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_isp_offline_bind_isp_and_cim");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_ynr_online_bind_pym)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_ynr_online_bind_pym");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_ynr_online_bind_wrongly)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_ynr_online_bind_wrongly");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_ynr_offline_bind_wrongly)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_ynr_offline_bind_wrongly");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_pym_online_bind_wrongly)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_pym_online_bind_wrongly");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_pym_offline_bind_gdc_idu)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_pym_offline_bind_gdc_idu");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_pym_offline_bind_wrongly)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_pym_offline_bind_wrongly");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_gdc_online_bind_wrongly)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_gdc_online_bind_wrongly");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_gdc_offline_bind_pym_idu)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_gdc_offline_bind_pym_idu");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_gdc_offline_bind_wrongly)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_gdc_offline_bind_wrongly");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_sth_online_bind_wrongly)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_sth_online_bind_wrongly");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_idu_online_bind_wrongly)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_idu_online_bind_wrongly");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vpm_idu_offline_bind_wrongly)
{
	test_api_func_case("param_test_hb_vio_misc, api_vpm_idu_offline_bind_wrongly");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), -HB_VIO_BIND_INIT_FAIL);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_input_mipi_enable_is_2)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_input_mipi_enable_is_2");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_input_mipi_width_is_8193)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_input_mipi_width_is_8193");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_input_mipi_height_is_5697)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_input_mipi_height_is_5697");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_input_mipi_format_is_1000)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_input_mipi_format_is_1000");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_input_mipi_vc_index_is_4)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_input_mipi_vc_index_is_4");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_input_mipi_rx_index_is_10)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_input_mipi_rx_index_is_10");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_input_mipi_function_enable_frame_id_is_2)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_input_mipi_function_enable_frame_id_is_2");
	EXPECT_EQ(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_input_mipi_function_enable_pattern_is_3)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_input_mipi_enable_pattern_is_3");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_input_mipi_function_skip_frame_is_1000)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_input_mipi_function_skip_frame_is_1000");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_input_mipi_ddr_in_wstride_is_8193)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_input_mipi_ddr_in_wstride_is_8193");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_input_mipi_ddr_in_pack_mode_is_1000)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_input_mipi_ddr_in_pack_mode_is_1000");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_cim_isp_cim_isp_flyby_is_1000)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_cim_isp_cim_isp_flyby_is_1000");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_cim_isp_wstride_is_8193)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_cim_isp_wstride_is_8193");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_cim_isp_pack_mode_is_1000)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_cim_isp_pack_mode_is_1000");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_cim_isp_roi_roi_en_is_1000)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_cim_isp_roi_roi_en_is_1000");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_cim_isp_roi_roi_x_is_8193)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_cim_isp_roi_roi_x_is_8193");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_cim_isp_roi_roi_y_is_4097)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_cim_isp_roi_roi_y_is_4097");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_cim_isp_roi_roi_width_is_8193)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_cim_isp_roi_roi_width_is_8193");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_cim_isp_roi_roi_height_is_4097)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_cim_isp_roi_roi_height_is_4097");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_cim_isp_rawds_rawds_en_is_1000)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_cim_isp_rawds_rawds_en_is_1000");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_cim_isp_rawds_rawds_mode_is_1000)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_cim_isp_rawds_rawds_mode_is_1000");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_cim_isp_cim_pym_flyby_is_1000)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_cim_isp_cim_pym_flyby_is_1000");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_roi_roi_en_is_1000)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_roi_roi_en_is_1000");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_roi_roi_x_is_8193)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_roi_roi_x_is_8193");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_roi_roi_y_is_4097)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_roi_roi_y_is_4097");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_roi_roi_width_is_8193)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_roi_roi_width_is_8193");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_roi_roi_height_is_4097)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_roi_roi_height_is_4097");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_emb_roi_roi_en_is_1000)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_emb_roi_roi_en_is_1000");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_emb_roi_roi_x_is_8193)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_emb_roi_roi_x_is_8193");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_emb_roi_roi_y_is_4097)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_emb_roi_roi_y_is_4097");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_emb_roi_roi_width_is_8193)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_emb_roi_roi_width_is_8193");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_emb_roi_roi_height_is_4097)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_emb_roi_roi_height_is_4097");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_emb_emb_en_is_1000)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_emb_emb_en_is_1000");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_emb_embeded_dependence_is_1000)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_emb_embeded_dependence_is_1000");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_emb_embeded_width_is_8193)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_emb_embeded_width_is_8193");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

TEST_F(param_test_hb_vio_misc, api_vin_cim_output_emb_embeded_height_is_4097)
{
	test_api_func_case("param_test_hb_vio_misc, api_vin_cim_output_emb_embeded_height_is_4097");
	EXPECT_LT(hb_vio_init(vio_cfg_file), 0);
	hb_vio_deinit();
}

}
}
}
