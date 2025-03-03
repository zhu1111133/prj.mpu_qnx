#include <fstream>
#include <iostream>
#include <unistd.h>
#include "gtest/gtest.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "vio_api_test.h"
#include "vio_api_utilities.h"
#include "vio_test_utilities.h"
#include "vio_test_imgs_and_cfgs.h"

using namespace std;

namespace vps
{
namespace vpm
{
namespace
{
class test_hb_vio_get_param : public ::testing::Test {
    protected:
	test_hb_vio_get_param()
	{
		// You can do set-up work for each test here.
	}
	~test_hb_vio_get_param()
	{
		// You can do clean-up work that doesn't throw exceptions here.
	}

	typedef enum GET_PARAM_BAD_CASE_S {
		NORMAL = 0,
		NULL_INFO,
		PIPE_ID_24,
		PIPE_ID_2,
		PIPE_ID_25
	} GET_PARAM_BAD_CASE_E;

	void api_test_get_param(VIO_INFO_TYPE_E info_type, int api_order, const char *vio_cfg, uint32_t pipe_mask,
				const char *cam_cfg, uint32_t cam_index, uint32_t cam_mask, int sensor_type, int loops,
				int expect_result, GET_PARAM_BAD_CASE_E bad_case)
	{
		uint32_t i = 0;
		int ret = 0;
		chn_img_info_t *img_info = NULL;
		if (bad_case != NULL_INFO) {
			if (info_type == HB_VIO_PYM_V3_IMG_INFO) {
				img_info = (chn_img_info_t *)malloc(sizeof(chn_img_info_t) * HB_VIO_PYM_MAX_LAYER);
			} else {
				img_info = (chn_img_info_t *)malloc(sizeof(chn_img_info_t));
			}
		}

		test_api_func_case("pipe_mask = %x", pipe_mask);

		ret = testSetUP(api_order, vio_cfg, pipe_mask, cam_cfg, cam_index, cam_mask, sensor_type);
		EXPECT_EQ(ret, 0);
		if (ret != 0) {
			testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
			free(img_info);
			return;
		}

		test_api_func_case("start test ,pipe mask = %x", pipe_mask);

		if (bad_case == PIPE_ID_24)
			pipe_mask = 1ul << (HB_VIO_PIPELINE_MAX - 1);
		if (bad_case == PIPE_ID_2)
			pipe_mask = 1ul << 1;
		if (bad_case == PIPE_ID_25)
			pipe_mask = 1ul << (HB_VIO_PIPELINE_MAX);

		for (i = 0; i < HB_VIO_PIPELINE_MAX + 1; i++) {
			if (BIT(i) & pipe_mask) {
				for (int j = 0; j < 2; j++) {
					if (bad_case != NULL_INFO) {
						if (info_type == HB_VIO_PYM_V3_IMG_INFO) {
							memset(img_info, 0,
							       sizeof(chn_img_info_t) * HB_VIO_PYM_MAX_LAYER);
						} else {
							memset(img_info, 0, sizeof(chn_img_info_t));
						}
					}
					EXPECT_EQ(hb_vio_get_param(i, info_type, img_info), expect_result);
				}
			}
		}
		if (bad_case != NULL_INFO) {
			free(img_info);
		}
		testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);

		test_api_func_case("end test ,pipe mask = %x", pipe_mask);
	}
};
TEST_F(test_hb_vio_get_param, get_param_pym_v3)
{
	test_api_func_case("hb_vio_get_param, get info type HB_VIO_PYM_V3_IMG_INFO");
	api_test_get_param(HB_VIO_PYM_V3_IMG_INFO, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, HB_VIO_NO_ERR, NORMAL);
}

TEST_F(test_hb_vio_get_param, get_param_isp)
{
	test_api_func_case("hb_vio_get_param, get info type HB_VIO_ISP_IMG_INFO");
	api_test_get_param(HB_VIO_ISP_IMG_INFO, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, HB_VIO_NO_ERR, NORMAL);
}

TEST_F(test_hb_vio_get_param, get_param_before_start_pym)
{
	test_api_func_case("hb_vio_get_param, before start pym");
	api_test_get_param(HB_VIO_PYM_V3_IMG_INFO, VIO_INIT, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, HB_VIO_NO_ERR, NORMAL);
}

TEST_F(test_hb_vio_get_param, get_param_before_start_isp)
{
	test_api_func_case("hb_vio_get_param, before start isp");
	api_test_get_param(HB_VIO_ISP_IMG_INFO, VIO_INIT, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, HB_VIO_NO_ERR, NORMAL);
}

TEST_F(test_hb_vio_get_param, get_param_after_stop_pym)
{
	test_api_func_case("hb_vio_get_param, after stop pym");
	api_test_get_param(HB_VIO_PYM_V3_IMG_INFO, VIO_STOP, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, HB_VIO_NO_ERR, NORMAL);
}

TEST_F(test_hb_vio_get_param, get_param_after_stop_isp)
{
	test_api_func_case("hb_vio_get_param, after stop isp");
	api_test_get_param(HB_VIO_ISP_IMG_INFO, VIO_STOP, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, HB_VIO_NO_ERR, NORMAL);
}

TEST_F(test_hb_vio_get_param, bad_case_get_param_callback_enable)
{
	test_api_func_case("hb_vio_get_param, get info type HB_VIO_CALLBACK_ENABLE");
	api_test_get_param(HB_VIO_CALLBACK_ENABLE, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, HB_VIO_NO_ERR, NORMAL);
}

TEST_F(test_hb_vio_get_param, bad_case_get_param_callback_disable)
{
	test_api_func_case("hb_vio_get_param, get info type HB_VIO_CALLBACK_DISABLE");
	api_test_get_param(HB_VIO_CALLBACK_DISABLE, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, HB_VIO_NO_ERR, NORMAL);
}

TEST_F(test_hb_vio_get_param, bad_case_get_param_ipu_size)
{
	test_api_func_case("hb_vio_get_param, get info type HB_VIO_IPU_SIZE_INFO");
	api_test_get_param(HB_VIO_IPU_SIZE_INFO, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, -HB_VIO_INVALID_INFO_TYPE, NORMAL);
}

TEST_F(test_hb_vio_get_param, bad_case_get_param_ipu_us)
{
	test_api_func_case("hb_vio_get_param, get info type HB_VIO_IPU_US_IMG_INFO");
	api_test_get_param(HB_VIO_IPU_US_IMG_INFO, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, -HB_VIO_INVALID_INFO_TYPE, NORMAL);
}

TEST_F(test_hb_vio_get_param, bad_case_get_param_ipu_ds0)
{
	test_api_func_case("hb_vio_get_param, get info type HB_VIO_IPU_DS0_IMG_INFO");
	api_test_get_param(HB_VIO_IPU_DS0_IMG_INFO, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, -HB_VIO_INVALID_INFO_TYPE, NORMAL);
}

TEST_F(test_hb_vio_get_param, bad_case_get_param_ipu_ds1)
{
	test_api_func_case("hb_vio_get_param, get info type HB_VIO_IPU_DS1_IMG_INFO");
	api_test_get_param(HB_VIO_IPU_DS1_IMG_INFO, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, -HB_VIO_INVALID_INFO_TYPE, NORMAL);
}

TEST_F(test_hb_vio_get_param, bad_case_get_param_ipu_ds2)
{
	test_api_func_case("hb_vio_get_param, get info type HB_VIO_IPU_DS2_IMG_INFO");
	api_test_get_param(HB_VIO_IPU_DS2_IMG_INFO, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, -HB_VIO_INVALID_INFO_TYPE, NORMAL);
}

TEST_F(test_hb_vio_get_param, bad_case_get_param_ipu_ds3)
{
	test_api_func_case("hb_vio_get_param, get info type HB_VIO_IPU_DS3_IMG_INFO");
	api_test_get_param(HB_VIO_IPU_DS3_IMG_INFO, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, -HB_VIO_INVALID_INFO_TYPE, NORMAL);
}

TEST_F(test_hb_vio_get_param, bad_case_get_param_ipu_ds4)
{
	test_api_func_case("hb_vio_get_param, get info type HB_VIO_IPU_DS4_IMG_INFO");
	api_test_get_param(HB_VIO_IPU_DS4_IMG_INFO, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, -HB_VIO_INVALID_INFO_TYPE, NORMAL);
}

TEST_F(test_hb_vio_get_param, bad_case_get_param_pym)
{
	test_api_func_case("hb_vio_get_param, get info type HB_VIO_PYM_IMG_INFO");
	api_test_get_param(HB_VIO_PYM_IMG_INFO, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, -HB_VIO_INVALID_INFO_TYPE, NORMAL);
}

TEST_F(test_hb_vio_get_param, bad_case_get_param_pym_v2)
{
	test_api_func_case("hb_vio_get_param, get info type HB_VIO_PYM_V2_IMG_INFO");
	api_test_get_param(HB_VIO_PYM_V2_IMG_INFO, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, -HB_VIO_INVALID_INFO_TYPE, NORMAL);
}

TEST_F(test_hb_vio_get_param, bad_case_get_param_max)
{
	test_api_func_case("hb_vio_get_param, get info type HB_VIO_INFO_MAX");
	api_test_get_param(HB_VIO_INFO_MAX, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, -HB_VIO_INVALID_INFO_TYPE, NORMAL);
}

TEST_F(test_hb_vio_get_param, bad_case_get_param_outofenum)
{
	test_api_func_case("hb_vio_get_param, get info type 15");
	api_test_get_param((VIO_INFO_TYPE_E)15, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, -HB_VIO_INVALID_INFO_TYPE, NORMAL);
}

TEST_F(test_hb_vio_get_param, get_param_null_info)
{
	test_api_func_case("hb_vio_get_param, get info null");
	api_test_get_param(HB_VIO_PYM_V3_IMG_INFO, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, -HB_VIO_GET_INFO_NULL, NULL_INFO);
}

TEST_F(test_hb_vio_get_param, get_param_pipeid_24)
{
	test_api_func_case("hb_vio_get_param, pipe id = 24");
	api_test_get_param(HB_VIO_PYM_V3_IMG_INFO, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, -HB_VIO_PIPELINE_NULL_POINTER, PIPE_ID_24);
}

TEST_F(test_hb_vio_get_param, get_param_pipeid_2)
{
	test_api_func_case("hb_vio_get_param, pipe id = 2");
	api_test_get_param(HB_VIO_PYM_V3_IMG_INFO, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, -HB_VIO_PIPELINE_NULL_POINTER, PIPE_ID_2);
}

TEST_F(test_hb_vio_get_param, get_param_before_init)
{
	test_api_func_case("hb_vio_get_param, before init");
	api_test_get_param(HB_VIO_PYM_V3_IMG_INFO, BEFORE_VIO_INIT, vio_cfg_file, vio_pipe_mask, cam_cfg_file,
			   cam_index, cam_port_mask, YUV_1080P, 100, -HB_VIO_PIPELINE_NULL_POINTER, NORMAL);
}

TEST_F(test_hb_vio_get_param, get_param_after_deinit)
{
	test_api_func_case("hb_vio_get_param, after deinit");
	api_test_get_param(HB_VIO_PYM_V3_IMG_INFO, VIO_DEINIT, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, -HB_VIO_PIPELINE_NULL_POINTER, NORMAL);
}

TEST_F(test_hb_vio_get_param, get_param_pym_v3_with_null_pym_cfg)
{
	// Only use when vpm json has null pym configuration
	test_api_func_case("hb_vio_get_param, get info type HB_VIO_PYM_V3_IMG_INFO");
	api_test_get_param(HB_VIO_PYM_V3_IMG_INFO, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, -HB_VIO_GET_INFO_NULL, NULL_INFO);
}

TEST_F(test_hb_vio_get_param, get_param_isp_with_null_isp_cfg)
{
	// Only use when vpm json has null isp configuration
	test_api_func_case("hb_vio_get_param, get info type HB_VIO_ISP_IMG_INFO");
	api_test_get_param(HB_VIO_ISP_IMG_INFO, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index,
			   cam_port_mask, YUV_1080P, 100, -HB_VIO_GET_INFO_NULL, NULL_INFO);
}

TEST_F(test_hb_vio_get_param, get_param_isp_with_no_isp_cfg)
{
	// Only use when vpm json has null isp configuration
	test_api_func_case("hb_vio_get_param, get info type HB_VIO_ISP_IMG_INFO");
	api_test_get_param(HB_VIO_ISP_IMG_INFO, VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p, vio_pipe_mask, cam_cfg_file,
			   cam_index, cam_port_mask, YUV_1080P, 100, -HB_VIO_ISP_NULL_POINTER, NORMAL);
}

TEST_F(test_hb_vio_get_param, get_param_pym_v3_with_no_pym_cfg)
{
	// Only use when vpm json has null pym configuration
	test_api_func_case("hb_vio_get_param, get info type HB_VIO_PYM_V3_IMG_INFO");
	api_test_get_param(HB_VIO_PYM_V3_IMG_INFO, VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p, vio_pipe_mask,
			   cam_cfg_file, cam_index, cam_port_mask, YUV_1080P, 100, -HB_VIO_PYM_NULL_POINTER, NORMAL);
}

TEST_F(test_hb_vio_get_param, get_param_pym_v3_with_invalid_pipe_id)
{
	// Only use when vpm json has null pym configuration
	test_api_func_case("hb_vio_get_param, get info type HB_VIO_PYM_V3_IMG_INFO");
	api_test_get_param(HB_VIO_PYM_V3_IMG_INFO, VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p, vio_pipe_mask,
			   cam_cfg_file, cam_index, cam_port_mask, YUV_1080P, 100, -HB_VIO_PIPELINE_ID_INVALID,
			   PIPE_ID_25);
}

}
}
}
