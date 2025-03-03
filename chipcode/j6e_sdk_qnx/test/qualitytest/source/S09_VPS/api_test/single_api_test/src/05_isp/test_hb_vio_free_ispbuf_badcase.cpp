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
class test_hb_vio_free_ispbuf_badcase : public ::testing::Test {
    protected:
	test_hb_vio_free_ispbuf_badcase()
	{
		// You can do set-up work for each test here.
	}
	~test_hb_vio_free_ispbuf_badcase()
	{
		// You can do clean-up work that doesn't throw exceptions here.
	}

	void api_test_with_cimdma_isp(int api_order, const char *vio_cfg, uint32_t pipe_mask, const char *cam_cfg,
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
				test_api_info("free_ispbuf test %u times...", get_loops);
				for (int j = 0; j < get_loops; j++) {
					test_api_info("j=%d", j);

					if (sensor_type == YUV_2160P)
						EXPECT_EQ(hb_vio_get_data(i, HB_VIO_ISP_YUV_DATA, &src_buf),
							  HB_VIO_NO_ERR);
					else
						EXPECT_EQ(hb_vio_get_data(i, HB_VIO_ISP_RAW_DATA, &src_buf),
							  HB_VIO_NO_ERR);
					EXPECT_EQ(hb_vio_free_ispbuf(i, &src_buf), HB_VIO_NO_ERR);
				}
			}
		}
		testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
	}
};

TEST_F(test_hb_vio_free_ispbuf_badcase, free_isp_buf_less_pipeid)
{
	test_api_func_case("hb_vio_free_ispbuf on isp, free_isp_buf_less_pipeid");

	int ret = testSetUP(VIO_START, cimdma_isp0_raw_out, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask,
			    sensor_type);
	if (ret != 0) {
		testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			hb_vio_buffer_t src_buf;
			test_api_info("free_ispbuf test %u times...", get_loops);
			for (int j = 0; j < get_loops; j++) {
				test_api_info("j=%d", j);
				EXPECT_EQ(hb_vio_get_data(i, HB_VIO_ISP_RAW_DATA, &src_buf), HB_VIO_NO_ERR);
				EXPECT_EQ(hb_vio_free_ispbuf(-1, &src_buf), -HB_VIO_PIPELINE_ID_INVALID);
				EXPECT_EQ(hb_vio_free_ispbuf(i, &src_buf), HB_VIO_NO_ERR);
			}
		}
	}
	testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

TEST_F(test_hb_vio_free_ispbuf_badcase, free_isp_buf_more_pipeid)
{
	test_api_func_case("hb_vio_free_ispbuf on isp, free_isp_buf_more_pipeid");

	int ret = testSetUP(VIO_START, cimdma_isp0_raw_out, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask,
			    sensor_type);
	if (ret != 0) {
		testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			hb_vio_buffer_t src_buf;
			test_api_info("free_ispbuf test %u times...", get_loops);
			for (int j = 0; j < get_loops; j++) {
				test_api_info("j=%d", j);
				EXPECT_EQ(hb_vio_get_data(i, HB_VIO_ISP_RAW_DATA, &src_buf), HB_VIO_NO_ERR);
				EXPECT_EQ(hb_vio_free_ispbuf(MAX_PIPE, &src_buf), -HB_VIO_PIPELINE_ID_INVALID);
				EXPECT_EQ(hb_vio_free_ispbuf(i, &src_buf), HB_VIO_NO_ERR);
			}
		}
	}
	testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

TEST_F(test_hb_vio_free_ispbuf_badcase, free_isp_buf_unexist_pipeid)
{
	test_api_func_case("hb_vio_free_ispbuf on isp, free_isp_buf_unexist_pipeid");

	int ret = testSetUP(VIO_START, cimdma_isp0_raw_out, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask,
			    sensor_type);
	if (ret != 0) {
		testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			hb_vio_buffer_t src_buf;
			test_api_info("free_ispbuf test %u times...", get_loops);
			for (int j = 0; j < get_loops; j++) {
				test_api_info("j=%d", j);
				EXPECT_EQ(hb_vio_get_data(i, HB_VIO_ISP_RAW_DATA, &src_buf), HB_VIO_NO_ERR);
				EXPECT_EQ(hb_vio_free_ispbuf(i + 1, &src_buf), -HB_VIO_PIPELINE_NULL_POINTER);
				EXPECT_EQ(hb_vio_free_ispbuf(i, &src_buf), HB_VIO_NO_ERR);
			}
		}
	}
	testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

TEST_F(test_hb_vio_free_ispbuf_badcase, free_isp_buf_null_dst)
{
	test_api_func_case("hb_vio_free_ispbuf on isp, free_isp_buf_null_dst");

	int ret = testSetUP(VIO_START, cimdma_isp0_raw_out, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask,
			    sensor_type);
	if (ret != 0) {
		testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			hb_vio_buffer_t src_buf;
			test_api_info("free_ispbuf test %u times...", get_loops);
			for (int j = 0; j < get_loops; j++) {
				test_api_info("j=%d", j);
				EXPECT_EQ(hb_vio_get_data(i, HB_VIO_ISP_RAW_DATA, &src_buf), HB_VIO_NO_ERR);
				EXPECT_EQ(hb_vio_free_ispbuf(i, NULL), -HB_VIO_ISP_BUF_NULL);
				EXPECT_EQ(hb_vio_free_ispbuf(i, &src_buf), HB_VIO_NO_ERR);
			}
		}
	}
	testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

TEST_F(test_hb_vio_free_ispbuf_badcase, free_isp_buf_no_isp_dst_buffer)
{
	test_api_func_case("hb_vio_free_ispbuf on isp, free_isp_buf_no_isp_dst_buffer");

	int ret = testSetUP(VIO_START, cimdma_isp0_raw_out, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask,
			    sensor_type);
	if (ret != 0) {
		testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t temp;
			test_api_info("free_ispbuf test %u times...", get_loops);
			for (int j = 0; j < get_loops; j++) {
				test_api_info("j=%d", j);
				EXPECT_EQ(hb_vio_get_data(i, HB_VIO_ISP_RAW_DATA, &src_buf), HB_VIO_NO_ERR);
				temp.img_info.data_type = HB_VIO_PYM_DATA_V3;
				EXPECT_EQ(hb_vio_free_ispbuf(i, &temp), -HB_VIO_PIPE_ENTITY_NULL_POINTER);
				EXPECT_EQ(hb_vio_free_ispbuf(i, &src_buf), HB_VIO_NO_ERR);
			}
		}
	}
	testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

TEST_F(test_hb_vio_free_ispbuf_badcase, free_isp_buf_before_init)
{
	test_api_func_case("hb_vio_free_ispbuf on isp, free_isp_buf_before_init");

	int ret = testSetUP(BEFORE_VIO_INIT, cimdma_isp0_raw_out, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask,
			    sensor_type);
	if (ret != 0) {
		testTearDown(BEFORE_VIO_INIT, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			hb_vio_buffer_t src_buf;
			test_api_info("free_ispbuf test %u times...", get_loops);
			for (int j = 0; j < get_loops; j++) {
				test_api_info("j=%d", j);
				EXPECT_EQ(hb_vio_free_ispbuf(i, &src_buf), -HB_VIO_PIPELINE_NULL_POINTER);
			}
		}
	}
	testTearDown(BEFORE_VIO_INIT, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

TEST_F(test_hb_vio_free_ispbuf_badcase, free_isp_buf_after_deinit)
{
	test_api_func_case("hb_vio_free_ispbuf on isp, free_isp_buf_after_deinit");

	int ret = testSetUP(VIO_DEINIT, cimdma_isp0_raw_out, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask,
			    sensor_type);
	if (ret != 0) {
		testTearDown(VIO_DEINIT, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			hb_vio_buffer_t src_buf;
			test_api_info("free_ispbuf test %u times...", get_loops);
			for (int j = 0; j < get_loops; j++) {
				test_api_info("j=%d", j);
				EXPECT_EQ(hb_vio_free_ispbuf(i, &src_buf), -HB_VIO_PIPELINE_NULL_POINTER);
			}
		}
	}
	testTearDown(VIO_DEINIT, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

TEST_F(test_hb_vio_free_ispbuf_badcase, free_isp_buf_befor_start)
{
	test_api_func_case("hb_vio_free_ispbuf on isp, free_isp_buf_befor_start");

	int ret = testSetUP(VIO_INIT, cimdma_isp0_raw_out, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask,
			    sensor_type);
	if (ret != 0) {
		testTearDown(VIO_INIT, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			hb_vio_buffer_t src_buf;
			test_api_info("free_ispbuf test %u times...", get_loops);
			for (int j = 0; j < get_loops; j++) {
				test_api_info("j=%d", j);
				EXPECT_EQ(hb_vio_start_pipeline(i), HB_VIO_NO_ERR);
				EXPECT_EQ(hb_vio_get_data(i, HB_VIO_ISP_RAW_DATA, &src_buf), HB_VIO_NO_ERR);
				EXPECT_EQ(hb_vio_stop_pipeline(i), HB_VIO_NO_ERR);
				EXPECT_EQ(hb_vio_free_ispbuf(i, &src_buf), HB_VIO_NO_ERR);
			}
		}
	}
	testTearDown(VIO_INIT, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

TEST_F(test_hb_vio_free_ispbuf_badcase, free_isp_buf_after_stop)
{
	test_api_func_case("hb_vio_free_ispbuf on isp, free_isp_buf_befor_start");

	int ret = testSetUP(VIO_STOP, cimdma_isp0_raw_out, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask,
			    sensor_type);
	if (ret != 0) {
		testTearDown(VIO_STOP, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			hb_vio_buffer_t src_buf;
			test_api_info("free_ispbuf test %u times...", get_loops);
			for (int j = 0; j < get_loops; j++) {
				test_api_info("j=%d", j);
				EXPECT_EQ(hb_vio_start_pipeline(i), HB_VIO_NO_ERR);
				EXPECT_EQ(hb_vio_get_data(i, HB_VIO_ISP_RAW_DATA, &src_buf), HB_VIO_NO_ERR);
				EXPECT_EQ(hb_vio_stop_pipeline(i), HB_VIO_NO_ERR);
				EXPECT_EQ(hb_vio_free_ispbuf(i, &src_buf), HB_VIO_NO_ERR);
			}
		}
	}
	testTearDown(VIO_STOP, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

TEST_F(test_hb_vio_free_ispbuf_badcase, free_isp_buf_two_times)
{
	test_api_func_case("hb_vio_free_ispbuf on isp, free_isp_buf_two_times");

	int ret = testSetUP(VIO_START, cimdma_isp0_raw_out, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask,
			    sensor_type);
	if (ret != 0) {
		testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & vio_pipe_mask) {
			hb_vio_buffer_t src_buf;
			test_api_info("free_ispbuf test %u times...", get_loops);
			for (int j = 0; j < get_loops; j++) {
				test_api_info("j=%d", j);
				EXPECT_EQ(hb_vio_get_data(i, HB_VIO_ISP_RAW_DATA, &src_buf), HB_VIO_NO_ERR);
				EXPECT_EQ(hb_vio_free_ispbuf(i, &src_buf), HB_VIO_NO_ERR);
				EXPECT_EQ(hb_vio_free_ispbuf(i, &src_buf), -HB_VIO_ISP_FREE_BUF_FAIL);
			}
		}
	}
	testTearDown(VIO_START, vio_pipe_mask, cam_index, cam_port_mask, sensor_type);
}

}
}
}