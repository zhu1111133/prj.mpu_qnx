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
class test_hb_vio_run_gdc : public ::testing::Test {
    protected:
	test_hb_vio_run_gdc()
	{
		// You can do set-up work for each test here.
	}
	~test_hb_vio_run_gdc()
	{
		// You can do clean-up work that doesn't throw exceptions here.
	}

	int is_gdc_opt = 0;
	void api_test_run_gdc(const char *gdc_cfg, uint32_t gdc_id, int rotate, int is_gdc_opt, int src_type,
			      int api_order, const char *vio_cfg, uint32_t pipe_mask, const char *cam_cfg,
			      uint32_t cam_index, uint32_t cam_mask, int sensor_type)
	{
		int ret = testWithGdcSetUP(gdc_cfg, gdc_id, rotate, is_gdc_opt, api_order, vio_cfg, pipe_mask, cam_cfg,
					   cam_index, cam_mask, sensor_type);
		if (ret != 0) {
			testWithGdcTearDown(gdc_cfg, gdc_id, rotate, is_gdc_opt, api_order, pipe_mask, cam_index,
					    cam_mask, sensor_type);
			return;
		}

		for (int i = 0; i < MAX_PIPE; i++) {
			if (BIT(i) & pipe_mask) {
				hb_vio_buffer_t src_buf;
				hb_vio_buffer_t gdc_buf;
				if (src_type == HB_VIO_ISP_YUV_DATA) {
					EXPECT_EQ(hb_vio_get_data(i, HB_VIO_ISP_YUV_DATA, &src_buf), HB_VIO_NO_ERR);
				} else if (src_type == HB_VIO_GDC_FEEDBACK_SRC_DATA) {
					ret += hb_vio_get_data(i, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf);
				}
				test_api_info("run_gdc test %u times...", get_loops);
				for (int j = 0; j < get_loops; j++) {
					test_api_info("j=%d", j);
					EXPECT_EQ(hb_vio_run_gdc(i, &src_buf, &gdc_buf, rotate), HB_VIO_NO_ERR);
					EXPECT_EQ(hb_vio_free_gdcbuf(i, &gdc_buf), HB_VIO_NO_ERR);
				}

				if (src_type == HB_VIO_ISP_YUV_DATA) {
					EXPECT_EQ(hb_vio_free_ispbuf(i, &src_buf), HB_VIO_NO_ERR);
				} else if (src_type == HB_VIO_GDC_FEEDBACK_SRC_DATA) {
					EXPECT_EQ(hb_vio_free_gdcbuf(i, &src_buf), HB_VIO_NO_ERR);
				}
			}
		}

		testWithGdcTearDown(gdc_cfg, gdc_id, rotate, is_gdc_opt, api_order, pipe_mask, cam_index, cam_mask,
				    sensor_type);
	}

	void api_test_run_gdc_badcase(int err_code, const char *gdc_cfg, uint32_t gdc_id, int rotate, int is_gdc_opt,
				      int src_type, int api_order, const char *vio_cfg, uint32_t pipe_mask,
				      const char *cam_cfg, uint32_t cam_index, uint32_t cam_mask, int sensor_type)
	{
		int ret = testWithGdcSetUP(gdc_cfg, gdc_id, rotate, is_gdc_opt, api_order, vio_cfg, pipe_mask, cam_cfg,
					   cam_index, cam_mask, sensor_type);
		if (ret != 0) {
			testWithGdcTearDown(gdc_cfg, gdc_id, rotate, is_gdc_opt, api_order, pipe_mask, cam_index,
					    cam_mask, sensor_type);
			return;
		}
		for (int i = 0; i < MAX_PIPE; i++) {
			if (BIT(i) & pipe_mask) {
				hb_vio_buffer_t src_buf;
				hb_vio_buffer_t gdc_buf;
				if (src_type == HB_VIO_ISP_YUV_DATA) {
					EXPECT_EQ(hb_vio_get_data(i, HB_VIO_ISP_YUV_DATA, &src_buf), HB_VIO_NO_ERR);
				} else if (src_type == HB_VIO_GDC_FEEDBACK_SRC_DATA) {
					ret += hb_vio_get_data(i, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf);
				}
				EXPECT_EQ(hb_vio_run_gdc(i, &src_buf, &gdc_buf, rotate), err_code);
				EXPECT_EQ(hb_vio_free_gdcbuf(i, &gdc_buf), HB_VIO_NO_ERR);

				if (src_type == HB_VIO_ISP_YUV_DATA) {
					EXPECT_EQ(hb_vio_free_ispbuf(i, &src_buf), HB_VIO_NO_ERR);
				} else if (src_type == HB_VIO_GDC_FEEDBACK_SRC_DATA) {
					EXPECT_EQ(hb_vio_free_gdcbuf(i, &src_buf), HB_VIO_NO_ERR);
				}
			}
		}
		testWithGdcTearDown(gdc_cfg, gdc_id, rotate, is_gdc_opt, api_order, pipe_mask, cam_index, cam_mask,
				    sensor_type);
	}
};

TEST_F(test_hb_vio_run_gdc, run_gdc_get_cfg)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_get_cfg");
	uint32_t pipe_mask = 1;
	api_test_run_gdc(gdc_cfg_file_0, gdc_id, 0, is_gdc_opt, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START,
			 vio_cfg_pipes_1_ddr_gdc_1080p, pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_gdc_parm_null)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_gdc_parm_null");
	int ret = 0;
	window_t windows;
	uint32_t wnd_num = 1;
	param_t gdc_param;
	uint64_t config_size = 0;
	EXPECT_EQ(hb_vio_gen_gdc_cfg(NULL, &windows, wnd_num, &g_config_buffer, &config_size),
		  -HB_VIO_GDC_GEN_INVALID_PARAMETER);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_gdc_wind_null)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_gdc_wind_null");
	int ret = 0;
	window_t *windows = NULL;
	uint32_t wnd_num = 1;
	param_t gdc_param;
	uint64_t config_size = 0;
	EXPECT_EQ(hb_vio_gen_gdc_cfg(&gdc_param, NULL, wnd_num, &g_config_buffer, &config_size),
		  -HB_VIO_GDC_GEN_INVALID_PARAMETER);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_gdc_wind_number_zero)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_gdc_wind_number_zero");
	int ret = 0;
	window_t windows;
	uint32_t wnd_num = 1;
	param_t gdc_param;
	uint64_t config_size = 0;
	gdc_param.format = FMT_SEMIPLANAR_420;
	EXPECT_EQ(hb_vio_gen_gdc_cfg(&gdc_param, &windows, 0, &g_config_buffer, &config_size),
		  -HB_VIO_GDC_GEN_INVALID_PARAMETER);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_gdc_cfg_null)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_gdc_cfg_null");
	int ret = 0;
	window_t windows;
	uint32_t wnd_num = 1;
	param_t gdc_param;
	uint64_t config_size = 0;
	EXPECT_EQ(hb_vio_gen_gdc_cfg(&gdc_param, &windows, wnd_num, NULL, &config_size),
		  -HB_VIO_GDC_GEN_INVALID_PARAMETER);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_gdc_cfg_size_null)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_gdc_cfg_size_null");
	int ret = 0;
	window_t windows;
	uint32_t wnd_num = 1;
	param_t gdc_param;
	uint64_t config_size = 0;
	EXPECT_EQ(hb_vio_gen_gdc_cfg(&gdc_param, &windows, wnd_num, &g_config_buffer, NULL),
		  -HB_VIO_GDC_GEN_INVALID_PARAMETER);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg");
	void *config_buffer = malloc(4000);
	hb_vio_init(vio_cfg_pipes_1_ddr_gdc_1080p);
	EXPECT_EQ(hb_vio_set_gdc_cfg(0, (uint32_t *)config_buffer, 4000), HB_VIO_NO_ERR);
	free(config_buffer);
	hb_vio_deinit();
}

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_unexit_pipeid)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_unexit_pipeid");
	void *config_buffer = malloc(4000);
	hb_vio_init(vio_cfg_pipes_1_ddr_gdc_1080p_pipe1);
	EXPECT_EQ(hb_vio_set_gdc_cfg(2, (uint32_t *)config_buffer, 4000), -HB_VIO_PIPELINE_NULL_POINTER);
	free(config_buffer);
	hb_vio_deinit();
}

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_out_max_pipeid)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_out_max_pipeid");
	void *config_buffer = malloc(4000);
	hb_vio_init(vio_cfg_pipes_1_ddr_gdc_1080p);
	EXPECT_EQ(hb_vio_set_gdc_cfg(HB_VIO_PIPELINE_MAX, (uint32_t *)config_buffer, 4000),
		  -HB_VIO_PIPELINE_ID_INVALID);
	free(config_buffer);
	hb_vio_deinit();
}

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_not_start)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_not_start");
	void *config_buffer = malloc(4000);
	hb_vio_init(vio_cfg_pipes_1_ddr_gdc_1080p);
	EXPECT_EQ(hb_vio_set_gdc_cfg(0, (uint32_t *)config_buffer, 4000), HB_VIO_NO_ERR);
	free(config_buffer);
	hb_vio_deinit();
}

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_no_gdc_cfg)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_no_gdc_cfg");
	void *config_buffer = malloc(4000);
	hb_vio_init(vio_cfg_pipes_1_ddr_isp_1080p);
	EXPECT_EQ(hb_vio_set_gdc_cfg(0, (uint32_t *)config_buffer, 4000), -HB_VIO_GDC_NULL_POINTER);
	free(config_buffer);
	hb_vio_deinit();
}

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_cfg_null)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_cfg_null");
	void *config_buffer = malloc(4000);
	hb_vio_init(vio_cfg_pipes_1_ddr_gdc_1080p);
	EXPECT_EQ(hb_vio_set_gdc_cfg(0, NULL, 4000), -HB_VIO_GDC_SET_CFG_NULL);
	free(config_buffer);
	hb_vio_deinit();
}

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_size_zero)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_size_zero");
	void *config_buffer = malloc(4000);
	hb_vio_init(vio_cfg_pipes_1_ddr_gdc_1080p);
	EXPECT_EQ(hb_vio_set_gdc_cfg(0, (uint32_t *)config_buffer, 0), -HB_VIO_GDC_SET_CFG_SIZE_INVALID);
	free(config_buffer);
	hb_vio_deinit();
}

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_before_init)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_before_init");
	void *config_buffer = malloc(4000);
	EXPECT_EQ(hb_vio_set_gdc_cfg(0, (uint32_t *)config_buffer, 4000), -HB_VIO_PIPELINE_NULL_POINTER);
	free(config_buffer);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_after_init)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_after_init");
	void *config_buffer = malloc(4000);
	hb_vio_init(vio_cfg_pipes_1_ddr_gdc_1080p);
	hb_vio_deinit();
	EXPECT_EQ(hb_vio_set_gdc_cfg(0, (uint32_t *)config_buffer, 4000), -HB_VIO_PIPELINE_NULL_POINTER);
	free(config_buffer);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_out_max_size)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_out_max_size");
	uint32_t size = 4 * 64 * 1024u + 1u;
	void *config_buffer = malloc(size);
	hb_vio_init(vio_cfg_pipes_1_ddr_gdc_1080p);
	EXPECT_EQ(hb_vio_set_gdc_cfg(0, (uint32_t *)config_buffer, size), -HB_VIO_GDC_SET_CFG_SIZE_INVALID);
	free(config_buffer);
	hb_vio_deinit();
}

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_opt)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_opt");
	void *config_buffer = malloc(4000);
	hb_vio_init(vio_cfg_pipes_1_ddr_gdc_1080p);
	EXPECT_EQ(hb_vio_set_gdc_cfg_opt(0, 0, (uint32_t *)config_buffer, 4000), HB_VIO_NO_ERR);
	free(config_buffer);
	hb_vio_deinit();
}

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_opt_unexsit_pipeid)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_opt_unexsit_pipeid");
	void *config_buffer = malloc(4000);
	hb_vio_init(vio_cfg_pipes_1_ddr_gdc_1080p);
	EXPECT_EQ(hb_vio_set_gdc_cfg_opt(2, 0, (uint32_t *)config_buffer, 4000), -HB_VIO_PIPELINE_NULL_POINTER);
	free(config_buffer);
	hb_vio_deinit();
}

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_opt_out_max_pipeid)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_opt_out_max_pipeid");
	void *config_buffer = malloc(4000);
	hb_vio_init(vio_cfg_pipes_1_ddr_gdc_1080p);
	EXPECT_EQ(hb_vio_set_gdc_cfg_opt(HB_VIO_PIPELINE_MAX, 0, (uint32_t *)config_buffer, 4000),
		  -HB_VIO_PIPELINE_ID_INVALID);
	free(config_buffer);
	hb_vio_deinit();
}

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_opt_not_start)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_opt_not_start");
	void *config_buffer = malloc(4000);
	hb_vio_init(vio_cfg_pipes_1_ddr_gdc_1080p);
	EXPECT_EQ(hb_vio_set_gdc_cfg_opt(0, 0, (uint32_t *)config_buffer, 4000), HB_VIO_NO_ERR);
	free(config_buffer);
	hb_vio_deinit();
}

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_opt_no_gdc_cfg)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_opt_no_gdc_cfg");
	void *config_buffer = malloc(4000);
	hb_vio_init(vio_cfg_pipes_1_ddr_isp_1080p);
	EXPECT_EQ(hb_vio_set_gdc_cfg_opt(0, 0, (uint32_t *)config_buffer, 4000), -HB_VIO_GDC_NULL_POINTER);
	free(config_buffer);
	hb_vio_deinit();
}

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_opt_cfg_null)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_opt_cfg_null");
	void *config_buffer = malloc(4000);
	hb_vio_init(vio_cfg_pipes_1_ddr_gdc_1080p);
	EXPECT_EQ(hb_vio_set_gdc_cfg_opt(0, 0, NULL, 4000), -HB_VIO_GDC_SET_CFG_NULL);
	free(config_buffer);
	hb_vio_deinit();
}

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_opt_cfg_size_zero)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_opt_cfg_size_zero");
	void *config_buffer = malloc(4000);
	hb_vio_init(vio_cfg_pipes_1_ddr_gdc_1080p);
	EXPECT_EQ(hb_vio_set_gdc_cfg_opt(0, 0, (uint32_t *)config_buffer, 0), -HB_VIO_GDC_SET_CFG_SIZE_INVALID);
	free(config_buffer);
	hb_vio_deinit();
}

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_opt_out_max_size)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_opt_out_max_size");
	uint32_t size = 4 * 64 * 1024u + 1u;
	void *config_buffer = malloc(size);
	hb_vio_init(vio_cfg_pipes_1_ddr_gdc_1080p);
	EXPECT_EQ(hb_vio_set_gdc_cfg_opt(0, 0, (uint32_t *)config_buffer, size), -HB_VIO_GDC_SET_CFG_SIZE_INVALID);
	free(config_buffer);
	hb_vio_deinit();
}

#ifdef J6E_PROJECT
TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_invalid_id)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_invalid_id");
	uint32_t size = 40 * 1024u;
	void *config_buffer = malloc(size);
	hb_vio_init(vio_cfg_pipes_1_ddr_gdc_1080p_pipe1);
	EXPECT_EQ(hb_vio_set_gdc_cfg_opt(1, 1, (uint32_t *)config_buffer, size), -HB_VIO_GDC_INVALID_HW_ID);
	free(config_buffer);
	hb_vio_deinit();
}

#else

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_opt_id_one)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_opt_id_one");
	void *config_buffer = malloc(4000);
	hb_vio_init(vio_cfg_pipes_1_ddr_gdc_1080p_pipe1);
	EXPECT_EQ(hb_vio_set_gdc_cfg_opt(1, 1, (uint32_t *)config_buffer, 4000), HB_VIO_NO_ERR);
	free(config_buffer);
	hb_vio_deinit();
}

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_invalid_id)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_invalid_id");
	uint32_t size = 40 * 1024u;
	void *config_buffer = malloc(size);
	hb_vio_init(vio_cfg_pipes_1_ddr_gdc_1080p_pipe1);
	EXPECT_EQ(hb_vio_set_gdc_cfg_opt(1, 2, (uint32_t *)config_buffer, size), -HB_VIO_GDC_INVALID_HW_ID);
	free(config_buffer);
	hb_vio_deinit();
}

#endif

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_opt_before_init)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_before_init");
	void *config_buffer = malloc(4000);
	EXPECT_EQ(hb_vio_set_gdc_cfg_opt(0, 0, (uint32_t *)config_buffer, 4000), -HB_VIO_PIPELINE_NULL_POINTER);
	free(config_buffer);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_set_gdc_cfg_opt_after_init)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_set_gdc_cfg_after_init");
	void *config_buffer = malloc(4000);
	hb_vio_init(vio_cfg_pipes_1_ddr_gdc_1080p);
	hb_vio_deinit();
	EXPECT_EQ(hb_vio_set_gdc_cfg_opt(0, 0, (uint32_t *)config_buffer, 4000), -HB_VIO_PIPELINE_NULL_POINTER);
	free(config_buffer);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_free_gdc_loop)
{
	test_api_func_case("hb_vio_run_gdc, run_gdc_free_gdc_loop");
	uint32_t pipe_mask = 1;
	api_test_run_gdc(gdc_cfg_file_0, gdc_id, 0, is_gdc_opt, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START,
			 vio_cfg_pipes_1_ddr_gdc_1080p, pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_feed_back_0)
{
	test_api_func_case("hb_vio_run_gdc, run gdc src run_gdc_feed_back_0, and rotate 0");
	uint32_t pipe_mask = 1;
	api_test_run_gdc(gdc_cfg_file_0, gdc_id, 0, is_gdc_opt, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START,
			 vio_cfg_pipes_1_ddr_gdc_1080p, pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_feed_back_90)
{
	test_api_func_case("hb_vio_run_gdc, run gdc src run_gdc_feed_back_90, and rotate 90");
	uint32_t pipe_mask = 1;
	api_test_run_gdc(gdc_cfg_file_90, gdc_id, 90, is_gdc_opt, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START,
			 vio_cfg_pipes_1_ddr_gdc_1080p_90, pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_feed_back_180)
{
	test_api_func_case("hb_vio_run_gdc, run gdc src run_gdc_feed_back_180, and rotate 180");
	uint32_t pipe_mask = 1;
	api_test_run_gdc(gdc_cfg_file_180, gdc_id, 180, is_gdc_opt, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START,
			 vio_cfg_pipes_1_ddr_gdc_1080p, pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_feed_back_270)
{
	test_api_func_case("hb_vio_run_gdc, run gdc src run_gdc_feed_back_270, and rotate 270");
	uint32_t pipe_mask = 1;
	api_test_run_gdc(gdc_cfg_file_270, gdc_id, 270, is_gdc_opt, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START,
			 vio_cfg_pipes_1_ddr_gdc_1080p_90, pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_unexit_pipeid)
{
	test_api_bad_case("hb_vio_run_gdc, run_gdc_unexit_pipeid");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testWithGdcSetUP(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p,
				   pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);
	if (ret != 0) {
		testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_START, pipe_mask, cam_index, pipe_mask,
				    FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			EXPECT_EQ(hb_vio_run_gdc(i + 1, &src_buf, &gdc_buf, rotate), -HB_VIO_PIPELINE_NULL_POINTER);
		}
	}
	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_out_max_pipeid)
{
	test_api_bad_case("hb_vio_run_gdc, run_gdc_out_max_pipeid");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testWithGdcSetUP(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p,
				   pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);
	if (ret != 0) {
		testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_START, pipe_mask, cam_index, pipe_mask,
				    FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			EXPECT_EQ(hb_vio_run_gdc(HB_VIO_PIPELINE_MAX, &src_buf, &gdc_buf, rotate),
				  -HB_VIO_PIPELINE_ID_INVALID);
		}
	}
	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_not_start)
{
	test_api_bad_case("hb_vio_run_gdc, run_gdc_not_start");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testWithGdcSetUP(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_INIT, vio_cfg_pipes_1_ddr_gdc_1080p,
				   pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);
	if (ret != 0) {
		testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_INIT, pipe_mask, cam_index, pipe_mask,
				    FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			ret = hb_vio_get_data(i, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf);
			EXPECT_EQ(hb_vio_run_gdc(i, &src_buf, &gdc_buf, rotate), -HB_VIO_INVALID_OPERATION);
		}
	}
	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_INIT, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_no_gdc_cfg)
{
	test_api_bad_case("hb_vio_run_gdc, run_gdc_no_gdc_cfg");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	EXPECT_EQ(hb_vio_init(vio_cfg_pipes_1_ddr_isp_1080p), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			memset(&src_buf, 0, sizeof(hb_vio_buffer_t));
			src_buf.img_addr.paddr[0] = 9;
			src_buf.img_addr.addr[0] = "test";
			EXPECT_EQ(hb_vio_run_gdc(i, &src_buf, &gdc_buf, rotate), -HB_VIO_GDC_NULL_POINTER);
		}
	}
	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_src_buf_null)
{
	test_api_bad_case("hb_vio_run_gdc, run_gdc_src_buf_null");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testWithGdcSetUP(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p,
				   pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);
	if (ret != 0) {
		testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_START, pipe_mask, cam_index, pipe_mask,
				    FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			EXPECT_EQ(hb_vio_run_gdc(i, NULL, &gdc_buf, rotate), -HB_VIO_GDC_RUN_SRC_BUF_NULL);
		}
	}
	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_dst_buf_null)
{
	test_api_bad_case("hb_vio_run_gdc, run_gdc_dst_buf_null");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testWithGdcSetUP(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p,
				   pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);
	if (ret != 0) {
		testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_START, pipe_mask, cam_index, pipe_mask,
				    FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			EXPECT_EQ(hb_vio_run_gdc(i, &src_buf, NULL, rotate), -HB_VIO_GDC_RUN_DST_BUF_NULL);
		}
	}
	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_rotate_less_zero)
{
	test_api_bad_case("hb_vio_run_gdc, run_gdc_rotate_less_zero");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testWithGdcSetUP(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p,
				   pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);
	if (ret != 0) {
		testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_START, pipe_mask, cam_index, pipe_mask,
				    FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			EXPECT_EQ(hb_vio_run_gdc(i, &src_buf, &gdc_buf, -1), -HB_VIO_GDC_RUN_INVALID_DEGREE);
		}
	}
	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_rotate_45)
{
	test_api_bad_case("hb_vio_run_gdc, run_gdc_rotate_45");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testWithGdcSetUP(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p,
				   pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);
	if (ret != 0) {
		testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_START, pipe_mask, cam_index, pipe_mask,
				    FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			EXPECT_EQ(hb_vio_run_gdc(i, &src_buf, &gdc_buf, 45), -HB_VIO_GDC_RUN_INVALID_DEGREE);
		}
	}
	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_before_vio_init)
{
	test_api_bad_case("hb_vio_run_gdc, run_gdc_before_vio_init");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testWithGdcSetUP(gdc_cfg_file_0, gdc_id, rotate, 0, BEFORE_VIO_INIT, vio_cfg_pipes_1_ddr_gdc_1080p,
				   pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);
	if (ret != 0) {
		testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, BEFORE_VIO_INIT, pipe_mask, cam_index, pipe_mask,
				    FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			EXPECT_EQ(hb_vio_run_gdc(i, &src_buf, &gdc_buf, rotate), -HB_VIO_PIPELINE_NULL_POINTER);
		}
	}
	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, BEFORE_VIO_INIT, pipe_mask, cam_index, pipe_mask,
			    FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_after_vio_deinit)
{
	test_api_bad_case("hb_vio_run_gdc, run gdc after vio deinit");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testWithGdcSetUP(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_DEINIT, vio_cfg_pipes_1_ddr_gdc_1080p,
				   pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);
	if (ret != 0) {
		testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_DEINIT, pipe_mask, cam_index, pipe_mask,
				    FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			EXPECT_EQ(hb_vio_run_gdc(i, &src_buf, &gdc_buf, rotate), -HB_VIO_PIPELINE_NULL_POINTER);
		}
	}
	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_DEINIT, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_before_start)
{
	test_api_bad_case("hb_vio_run_gdc, run_gdc_before_start");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testWithGdcSetUP(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_INIT, vio_cfg_pipes_1_ddr_gdc_1080p,
				   pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);
	if (ret != 0) {
		testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_INIT, pipe_mask, cam_index, pipe_mask,
				    FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			memset(&src_buf, 0, sizeof(hb_vio_buffer_t));
			src_buf.img_addr.paddr[0] = 9;

			EXPECT_EQ(hb_vio_run_gdc(i, &src_buf, &gdc_buf, rotate), -HB_VIO_INVALID_OPERATION);
		}
	}
	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_INIT, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc, run_gdc_after_stop)
{
	test_api_bad_case("hb_vio_run_gdc, run_gdc_after_stop");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testWithGdcSetUP(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_STOP, vio_cfg_pipes_1_ddr_gdc_1080p,
				   pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);
	if (ret != 0) {
		testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_STOP, pipe_mask, cam_index, pipe_mask,
				    FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			memset(&src_buf, 0, sizeof(hb_vio_buffer_t));
			src_buf.img_addr.paddr[0] = 9;

			EXPECT_EQ(hb_vio_run_gdc(i, &src_buf, &gdc_buf, rotate), -HB_VIO_INVALID_OPERATION);
		}
	}
	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, rotate, 0, VIO_STOP, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

}
}
}
