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
class test_hb_vio_run_pym : public ::testing::Test {
    protected:
	test_hb_vio_run_pym()
	{
		// You can do set-up work for each test here.
	}
	~test_hb_vio_run_pym()
	{
		// You can do clean-up work that doesn't throw exceptions here.
	}

	void api_test_with_pym_fb(int api_order, const char *vio_cfg, uint32_t pipe_mask, const char *cam_cfg,
				  uint32_t cam_index, uint32_t cam_mask, int sensor_type)
	{
		int ret = testSetUP(api_order, vio_cfg, pipe_mask, cam_cfg, cam_index, cam_mask, sensor_type);
		if (ret != 0) {
			testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
			return;
		}
		for (int i = 0; i < MAX_PIPE; i++) {
			if (BIT(i) & pipe_mask) {
				hb_vio_buffer_t src_buf;
				pym_buffer_v3_t pym_buf;
				//ret += testPYMFeedback(i, &src_buf, fb_8m_yuv);
				test_api_info("run_pym test %u times...", get_loops);
				ret = hb_vio_get_data(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
				for (int j = 0; j < get_loops; j++) {
					test_api_info("j=%d", j);
					EXPECT_EQ(hb_vio_run_pym(i, &src_buf), HB_VIO_NO_ERR);
					EXPECT_EQ(hb_vio_get_data(i, HB_VIO_PYM_DATA_V3, &pym_buf), HB_VIO_NO_ERR);
					EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, &pym_buf), HB_VIO_NO_ERR);
				}
				EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf), HB_VIO_NO_ERR);
			}
		}
		testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
	}

	void api_test_with_pym_ddr_pym(int data_type, int api_order, const char *vio_cfg, uint32_t pipe_mask,
				       const char *cam_cfg, uint32_t cam_index, uint32_t cam_mask, int sensor_type)
	{
		int ret = testSetUP(api_order, vio_cfg, pipe_mask, cam_cfg, cam_index, cam_mask, sensor_type);
		if (ret != 0) {
			testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
			return;
		}
		for (int i = 0; i < MAX_PIPE; i++) {
			if (BIT(i) & pipe_mask) {
				hb_vio_buffer_t src_buf;
				pym_buffer_v3_t pym_buf;
				test_api_info("run_pym test %u times...", get_loops);
				for (int j = 0; j < get_loops; j++) {
					test_api_info("j=%d", j);
					EXPECT_EQ(hb_cam_get_data(i, HB_CAM_YUV_DATA, &src_buf), HB_VIO_NO_ERR);
					EXPECT_EQ(hb_vio_run_pym(i, &src_buf), HB_VIO_NO_ERR);
					EXPECT_EQ(hb_vio_get_data(i, HB_VIO_PYM_DATA_V3, &pym_buf), HB_VIO_NO_ERR);
					EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, &pym_buf), HB_VIO_NO_ERR);
					EXPECT_EQ(hb_cam_free_data(i, HB_CAM_YUV_DATA, &src_buf), HB_VIO_NO_ERR);
				}
			}
		}
		testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
	}
	void api_test_with_isp_ddr_pym(int data_type, int api_order, const char *vio_cfg, uint32_t pipe_mask,
				       const char *cam_cfg, uint32_t cam_index, uint32_t cam_mask, int sensor_type)
	{
		int ret = testSetUP(api_order, vio_cfg, pipe_mask, cam_cfg, cam_index, cam_mask, sensor_type);
		if (ret != 0) {
			testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
			return;
		}
		for (int i = 0; i < MAX_PIPE; i++) {
			if (BIT(i) & pipe_mask) {
				hb_vio_buffer_t src_buf;
				pym_buffer_v3_t pym_buf;
				test_api_info("run_pym test %u times...", get_loops);
				for (int j = 0; j < get_loops; j++) {
					test_api_info("j=%d", j);
					EXPECT_EQ(hb_vio_get_data(i, HB_VIO_ISP_YUV_DATA, &src_buf), HB_VIO_NO_ERR);
					EXPECT_EQ(hb_vio_run_pym(i, &src_buf), HB_VIO_NO_ERR);
					EXPECT_EQ(hb_vio_free_ispbuf(i, &src_buf), HB_VIO_NO_ERR);
					EXPECT_EQ(hb_vio_get_data(i, HB_VIO_PYM_DATA_V3, &pym_buf), HB_VIO_NO_ERR);
					EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, &pym_buf), HB_VIO_NO_ERR);
				}
			}
		}
		testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
	}
};

TEST_F(test_hb_vio_run_pym, run_pym0_HB_VIO_PYM_FEEDBACK_SRC_DATA_4k)
{
	test_api_func_case("hb_vio_run_pym on pym0, src:HB_VIO_PYM_FEEDBACK_SRC_DATA 4k");
	api_test_with_pym_fb(VIO_START, vio_cfg_pipe_1, 1, cam_cfg_file, cam_index, 1, FEEDBACK);
}

TEST_F(test_hb_vio_run_pym, run_pym0_HB_VIO_CIM_YUV_DATA)
{
	test_api_func_case("hb_vio_run_pym on pym0, src:HB_VIO_CIM_YUV_DATA 1080P");
	api_test_with_pym_ddr_pym(HB_VIO_CIM_YUV_DATA, VIO_START, cimdma_ddr_yuv_ddr_pym0, 1, cam_cfg_file, cam_index,
				  1, YUV_1080P);
}

TEST_F(test_hb_vio_run_pym, run_pym0_HB_VIO_ISP_YUV_DATA)
{
	test_api_func_case("hb_vio_run_pym on pym0, src:HB_VIO_ISP_YUV_DATA 1080P");
	api_test_with_isp_ddr_pym(HB_VIO_ISP_YUV_DATA, VIO_START, cimdma_isp0_ddr_pym0, 1, cam_cfg_file, cam_index, 1,
				  RAW_1080P);
}

TEST_F(test_hb_vio_run_pym, run_pym_less_pipe_id)
{
	test_api_bad_case("hb_vio_run_pym on pym0, run_pym_less_pipe_id");
	int ret = testSetUP(VIO_START, cimdma_isp0_ddr_pym0, 1, cam_cfg_file, cam_index, 1, FEEDBACK);
	if (ret != 0) {
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & 1) {
			hb_vio_buffer_t src_buf;
			ret = hb_vio_get_data(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
			EXPECT_EQ(hb_vio_run_pym(-1, &src_buf), -HB_VIO_PIPELINE_ID_INVALID);
		}
	}
	testTearDown(VIO_START, 1, cam_index, 1, FEEDBACK);
}

TEST_F(test_hb_vio_run_pym, run_pym_more_pipe_id)
{
	test_api_bad_case("hb_vio_run_pym on pym0, run_pym_more_pipe_id");
	int ret = testSetUP(VIO_START, cimdma_isp0_ddr_pym0, 1, cam_cfg_file, cam_index, 1, FEEDBACK);
	if (ret != 0) {
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & 1) {
			hb_vio_buffer_t src_buf;
			ret = hb_vio_get_data(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
			EXPECT_EQ(hb_vio_run_pym(MAX_PIPE, &src_buf), -HB_VIO_PIPELINE_ID_INVALID);
		}
	}
	testTearDown(VIO_START, 1, cam_index, 1, FEEDBACK);
}

TEST_F(test_hb_vio_run_pym, run_pym_unexist_pipe_id)
{
	test_api_bad_case("hb_vio_run_pym on pym0, run_pym_unexist_pipe_id");
	int ret = testSetUP(VIO_START, cimdma_isp0_ddr_pym0, 1, cam_cfg_file, cam_index, 1, FEEDBACK);
	if (ret != 0) {
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & 1) {
			hb_vio_buffer_t src_buf;
			ret = hb_vio_get_data(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
			EXPECT_EQ(hb_vio_run_pym(i + 1, &src_buf), -HB_VIO_PIPELINE_NULL_POINTER);
		}
	}
	testTearDown(VIO_START, 1, cam_index, 1, FEEDBACK);
}

TEST_F(test_hb_vio_run_pym, run_pym_null_src)
{
	test_api_bad_case("hb_vio_run_pym on pym0, run_pym_null_src");
	int ret = testSetUP(VIO_START, cimdma_isp0_ddr_pym0, 1, cam_cfg_file, cam_index, 1, FEEDBACK);
	if (ret != 0) {
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & 1) {
			hb_vio_buffer_t src_buf;
			ret = hb_vio_get_data(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
			EXPECT_EQ(hb_vio_run_pym(i, NULL), -HB_VIO_PYM_BUF_NULL);
		}
	}
	testTearDown(VIO_START, 1, cam_index, 1, FEEDBACK);
}

TEST_F(test_hb_vio_run_pym, run_pym_before_vio_start)
{
	test_api_bad_case("hb_vio_run_pym on pym, run_pym_before_vio_start");
	int ret = testSetUP(VIO_INIT, cimdma_isp0_ddr_pym0, 1, cam_cfg_file, cam_index, 1, FEEDBACK);
	if (ret != 0) {
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & 1) {
			hb_vio_buffer_t src_buf;
			EXPECT_EQ(hb_vio_run_pym(i, &src_buf), -HB_VIO_INVALID_OPERATION);
		}
	}
	testTearDown(VIO_START, 1, cam_index, 1, FEEDBACK);
}

TEST_F(test_hb_vio_run_pym, run_pym_after_vio_stop)
{
	test_api_bad_case("hb_vio_run_pym on pym, run_pym_after_vio_stop");
	int ret = testSetUP(VIO_STOP, cimdma_isp0_ddr_pym0, 1, cam_cfg_file, cam_index, 1, FEEDBACK);
	if (ret != 0) {
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & 1) {
			hb_vio_buffer_t src_buf;
			EXPECT_EQ(hb_vio_run_pym(i, &src_buf), -HB_VIO_INVALID_OPERATION);
		}
	}
	testTearDown(VIO_START, 1, cam_index, 1, FEEDBACK);
}

TEST_F(test_hb_vio_run_pym, run_pym_before_vio_deinit)
{
	test_api_bad_case("hb_vio_run_pym on pym, run_pym_before_vio_deinit");
	int ret = testSetUP(BEFORE_VIO_INIT, cimdma_isp0_ddr_pym0, 1, cam_cfg_file, cam_index, 1, FEEDBACK);
	if (ret != 0) {
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & 1) {
			hb_vio_buffer_t src_buf = {0};
			EXPECT_EQ(hb_vio_run_pym(i, &src_buf), -HB_VIO_PIPELINE_NULL_POINTER);
		}
	}
	testTearDown(VIO_START, 1, cam_index, 1, FEEDBACK);
}
TEST_F(test_hb_vio_run_pym, run_pym_after_vio_deinit)
{
	test_api_bad_case("hb_vio_run_pym on pym, run_pym_after_vio_deinit");
	int ret = testSetUP(VIO_DEINIT, cimdma_isp0_ddr_pym0, 1, cam_cfg_file, cam_index, 1, FEEDBACK);
	if (ret != 0) {
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & 1) {
			hb_vio_buffer_t src_buf;
			EXPECT_EQ(hb_vio_run_pym(i, &src_buf), -HB_VIO_PIPELINE_NULL_POINTER);
		}
	}
	testTearDown(VIO_START, 1, cam_index, 1, FEEDBACK);
}

}
}
}