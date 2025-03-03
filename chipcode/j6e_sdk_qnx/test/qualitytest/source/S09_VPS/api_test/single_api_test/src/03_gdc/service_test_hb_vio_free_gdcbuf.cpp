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

#define get_loops_gdcbuf 100

using namespace std;

namespace vps
{
namespace vpm
{
namespace
{
class service_test_hb_vio_free_gdcbuf : public ::testing::Test {
    protected:
	service_test_hb_vio_free_gdcbuf()
	{
		// You can do set-up work for each test here.
	}
	~service_test_hb_vio_free_gdcbuf()
	{
		// You can do clean-up work that doesn't throw exceptions here.
	}
	gdc_config_t gdc_user_cfg_affine_1080 = {
		0x0, // config_addr
		3110400, // config_size
		1920, // input_width
		1080, // input_height
		1920, // input_stride
		1920, // output_width
		1080, // output_height
		1920, // output_stride
		0, // div_width
		0, // div_height
		2, // total_planes
		0, // sequential_mode
	};
	int is_gdc_opt = 1;

	void api_test_run_gdc(const char *gdc_cfg, uint32_t gdc_id, int rotate, int src_type, int api_order,
			      const char *vio_cfg, uint32_t pipe_mask, const char *cam_cfg, uint32_t cam_index,
			      uint32_t cam_mask, int sensor_type)
	{
		int ret = testSetUP(api_order, vio_cfg, pipe_mask, cam_cfg, cam_index, cam_mask, sensor_type);
		if (ret != 0) {
			testWithGdcTearDown(gdc_cfg, gdc_id, rotate, 0, api_order, pipe_mask, cam_index, cam_mask,
					    sensor_type);
			return;
		}
	}
};

TEST_F(service_test_hb_vio_free_gdcbuf, run_gdc_unexit_pipeid)
{
	test_api_func_case("service_test_hb_vio_free_gdcbuf, run_gdc_unexit_pipeid");
	uint32_t pipe_mask = 1;
	api_test_run_gdc(gdc_cfg_file_0, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START,
			 vio_cfg_ddr_gdc_1080p_adv_service, pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);

	hb_vio_buffer_t src_buf;
	hb_vio_get_data(0, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf);
	EXPECT_EQ(hb_vio_free_gdcbuf(1, &src_buf), -HB_VIO_PIPELINE_NULL_POINTER);
	EXPECT_EQ(hb_vio_free_gdcbuf(0, &src_buf), HB_VIO_NO_ERR);

	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, 0, 0, VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(service_test_hb_vio_free_gdcbuf, run_gdc_out_max_pipeid)
{
	test_api_bad_case("service_test_hb_vio_free_gdcbuf, run_gdc_out_max_pipeid");
	uint32_t pipe_mask = 1;
	api_test_run_gdc(gdc_cfg_file_0, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START,
			 vio_cfg_ddr_gdc_1080p_adv_service, pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);

	hb_vio_buffer_t src_buf;
	hb_vio_get_data(0, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf);
	EXPECT_EQ(hb_vio_free_gdcbuf(HB_VIO_PIPELINE_MAX, &src_buf), -HB_VIO_CLIENT_BAD_PIPEID);
	EXPECT_EQ(hb_vio_free_gdcbuf(0, &src_buf), HB_VIO_NO_ERR);
	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, 0, 0, VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(service_test_hb_vio_free_gdcbuf, run_gdc_not_start)
{
	test_api_bad_case("service_test_hb_vio_free_gdcbuf, run_gdc_not_start");
	uint32_t pipe_mask = 1;
	api_test_run_gdc(gdc_cfg_file_0, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START,
			 vio_cfg_ddr_gdc_1080p_adv_service, pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);

	hb_vio_buffer_t src_buf;
	hb_vio_buffer_t gdc_buf;
	hb_vio_get_data(0, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf);
	hb_vio_stop_pipeline(0);
	EXPECT_EQ(hb_vio_free_gdcbuf(0, &src_buf), HB_VIO_NO_ERR);

	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, 0, 0, VIO_INIT, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(service_test_hb_vio_free_gdcbuf, run_gdc_dst_buf_null)
{
	test_api_bad_case("service_test_hb_vio_free_gdcbuf, run_gdc_dst_buf_null");
	uint32_t pipe_mask = 1;
	api_test_run_gdc(gdc_cfg_file_0, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START,
			 vio_cfg_ddr_gdc_1080p_adv_service, pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);

	hb_vio_buffer_t src_buf;
	hb_vio_get_data(0, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf);
	EXPECT_EQ(hb_vio_free_gdcbuf(0, NULL), -HB_VIO_CLIENT_PARAM_NULL);
	EXPECT_EQ(hb_vio_free_gdcbuf(0, &src_buf), HB_VIO_NO_ERR);

	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, 0, 0, VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(service_test_hb_vio_free_gdcbuf, run_gdc_not_gdc_buffer)
{
	test_api_bad_case("service_test_hb_vio_free_gdcbuf, run_gdc_not_gdc_buffer");
	uint32_t pipe_mask = 1;
	api_test_run_gdc(gdc_cfg_file_0, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START,
			 vio_cfg_ddr_gdc_1080p_adv_service, pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);

	hb_vio_buffer_t src_buf;
	hb_vio_get_data(0, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf);
	src_buf.img_info.data_type = HB_VIO_PYM_DATA_V3;
	EXPECT_EQ(hb_vio_free_gdcbuf(0, &src_buf), -HB_VIO_CLIENT_BAD_TYPE);
	src_buf.img_info.data_type = HB_VIO_GDC_FEEDBACK_SRC_DATA;
	EXPECT_EQ(hb_vio_free_gdcbuf(0, &src_buf), HB_VIO_NO_ERR);

	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, 0, 0, VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(service_test_hb_vio_free_gdcbuf, before_init)
{
	test_api_bad_case("service_test_hb_vio_free_gdcbuf, before_init");
	uint32_t pipe_mask = 1;
	api_test_run_gdc(gdc_cfg_file_0, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, BEFORE_VIO_INIT,
			 vio_cfg_ddr_gdc_1080p_adv_service, pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);

	hb_vio_buffer_t src_buf = {0};
	EXPECT_EQ(hb_vio_free_gdcbuf(0, &src_buf), -HB_VIO_PIPELINE_NULL_POINTER);
	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, 0, 0, BEFORE_VIO_INIT, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(service_test_hb_vio_free_gdcbuf, after_deinit)
{
	test_api_bad_case("service_test_hb_vio_free_gdcbuf, after_deinit");
	uint32_t pipe_mask = 1;
	api_test_run_gdc(gdc_cfg_file_0, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_DEINIT,
			 vio_cfg_ddr_gdc_1080p_adv_service, pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);

	hb_vio_buffer_t src_buf;
	EXPECT_EQ(hb_vio_free_gdcbuf(0, &src_buf), -HB_VIO_PIPELINE_NULL_POINTER);
	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, 0, 0, VIO_DEINIT, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(service_test_hb_vio_free_gdcbuf, run_gdc_before_start)
{
	test_api_bad_case("service_test_hb_vio_free_gdcbuf, run_gdc_not_gdc_buffer");
	uint32_t pipe_mask = 1;
	api_test_run_gdc(gdc_cfg_file_0, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_INIT,
			 vio_cfg_ddr_gdc_1080p_adv_service, pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);

	hb_vio_buffer_t src_buf;
	src_buf.img_info.data_type = HB_VIO_GDC_FEEDBACK_SRC_DATA;
	EXPECT_EQ(hb_vio_free_gdcbuf(0, &src_buf), -HB_VIO_INVALID_OPERATION);
	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, 0, 0, VIO_INIT, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(service_test_hb_vio_free_gdcbuf, run_gdc_after_stop)
{
	test_api_bad_case("service_test_hb_vio_free_gdcbuf, run_gdc_after_stop");
	uint32_t pipe_mask = 1;
	api_test_run_gdc(gdc_cfg_file_0, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START,
			 vio_cfg_ddr_gdc_1080p_adv_service, pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);

	hb_vio_buffer_t src_buf;
	hb_vio_buffer_t gdc_buf;
	hb_vio_get_data(0, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf);
	hb_vio_stop_pipeline(0);
	EXPECT_EQ(hb_vio_free_gdcbuf(0, &src_buf), HB_VIO_NO_ERR);

	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, 0, 0, VIO_INIT, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(service_test_hb_vio_free_gdcbuf, free_two_times)
{
	test_api_bad_case("service_test_hb_vio_free_gdcbuf, free_two_times");
	uint32_t pipe_mask = 1;
	api_test_run_gdc(gdc_cfg_file_0, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START,
			 vio_cfg_ddr_gdc_1080p_adv_service, pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);

	hb_vio_buffer_t src_buf;
	hb_vio_get_data(0, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf);

	EXPECT_EQ(hb_vio_free_gdcbuf(0, &src_buf), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_free_gdcbuf(0, &src_buf), -HB_VIO_GDC_FREE_BUF_FAIL);

	testWithGdcTearDown(gdc_cfg_file_0, gdc_id, 0, 0, VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

}
}
}
