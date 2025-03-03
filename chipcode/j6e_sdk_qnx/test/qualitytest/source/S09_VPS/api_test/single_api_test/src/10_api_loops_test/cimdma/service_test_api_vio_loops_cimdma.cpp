#include <fstream>
#include <iostream>
#include <unistd.h>
#include "gtest/gtest.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
//#include "cam_common.h"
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
class service_test_api_vio_loops_cimdma : public ::testing::Test {
    protected:
	service_test_api_vio_loops_cimdma()
	{
		// You can do set-up work for each test here.
	}
	~service_test_api_vio_loops_cimdma()
	{
		// You can do clean-up work that doesn't throw exceptions here.
	}

	// int inner_loops = 150;
	void api_test_vio_cam_init_deinit_loops(const char *vio_cfg, uint32_t pipe_mask, const char *cam_cfg,
						uint32_t cam_index, uint32_t cam_mask)
	{
		test_api_info("vio_cam_init_deinit test %u times...", get_loops);
		for (int k = 0; k < get_loops; k++) {
			test_api_info("loop k=%d", k);
			EXPECT_EQ(hb_vio_init(vio_cfg), HB_VIO_NO_ERR);
			EXPECT_EQ(hb_cam_init(cam_index, cam_cfg), HB_VIO_NO_ERR);
			EXPECT_EQ(hb_cam_deinit(cam_index), HB_VIO_NO_ERR);
			EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
		}
	}

	void api_test_vio_cam_start_stop_loops(const char *vio_cfg, uint32_t pipe_mask, const char *cam_cfg,
					       uint32_t cam_index, uint32_t cam_mask)
	{
		test_api_info("vio_cam_init_deinit test %u times...", get_loops);
		EXPECT_EQ(hb_vio_init(vio_cfg), HB_VIO_NO_ERR);
		EXPECT_EQ(hb_cam_init(cam_index, cam_cfg), HB_VIO_NO_ERR);
		for (int k = 0; k < get_loops; k++) {
			test_api_info("loop k=%d", k);
			for (uint32_t i = 0; i < MAX_PIPE; i++) {
				if (BIT(i) & pipe_mask) {
					EXPECT_EQ(hb_vio_start_pipeline(i), HB_VIO_NO_ERR);
				}
				if (BIT(i) & cam_mask) {
					EXPECT_EQ(hb_cam_start(i), RET_OK);
				}
			}
			for (uint32_t i = 0; i < MAX_PIPE; i++) {
				if (BIT(i) & cam_mask) {
					EXPECT_EQ(hb_cam_stop(i), RET_OK);
				}
				if (BIT(i) & pipe_mask) {
					EXPECT_EQ(hb_vio_stop_pipeline(i), HB_VIO_NO_ERR);
				}
			}
		}
		EXPECT_EQ(hb_cam_deinit(cam_index), HB_VIO_NO_ERR);
		EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
	}

	void api_test_vio_cam_init_deinit_start_stop_loops(const char *vio_cfg, uint32_t pipe_mask, const char *cam_cfg,
							   uint32_t cam_index, uint32_t cam_mask)
	{
		test_api_info("vio_cam_init_deinit test %u times...", get_loops);

		for (int k = 0; k < get_loops; k++) {
			test_api_info("loop k=%d", k);
			EXPECT_EQ(hb_vio_init(vio_cfg), HB_VIO_NO_ERR);
			EXPECT_EQ(hb_cam_init(cam_index, cam_cfg), HB_VIO_NO_ERR);
			for (uint32_t i = 0; i < MAX_PIPE; i++) {
				if (BIT(i) & pipe_mask) {
					EXPECT_EQ(hb_vio_start_pipeline(i), HB_VIO_NO_ERR);
				}
				if (BIT(i) & cam_mask) {
					EXPECT_EQ(hb_cam_start(i), RET_OK);
				}
			}
			for (uint32_t i = 0; i < MAX_PIPE; i++) {
				if (BIT(i) & cam_mask) {
					EXPECT_EQ(hb_cam_stop(i), RET_OK);
				}
				if (BIT(i) & pipe_mask) {
					EXPECT_EQ(hb_vio_stop_pipeline(i), HB_VIO_NO_ERR);
				}
			}
			EXPECT_EQ(hb_cam_deinit(cam_index), HB_VIO_NO_ERR);
			EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
		}
	}

	void api_test_vio_cam_get_free_data_loops(const char *vio_cfg, uint32_t pipe_mask, const char *cam_cfg,
						  uint32_t cam_index, uint32_t cam_mask)
	{
		test_api_info("vio_cam_init_deinit test %u times...", get_loops);
		pym_buffer_v3_t pym_buf;
		int32_t ret = 0;
		for (int k = 0; k < (get_loops / 50 + 1); k++) {
			test_api_info("loop k=%d", k);
			EXPECT_EQ(hb_vio_init(vio_cfg), HB_VIO_NO_ERR);
			EXPECT_EQ(hb_cam_init(cam_index, cam_cfg), HB_VIO_NO_ERR);
			for (uint32_t i = 0; i < MAX_PIPE; i++) {
				if (BIT(i) & pipe_mask) {
					EXPECT_EQ(hb_vio_start_pipeline(i), HB_VIO_NO_ERR);
				}
				if (BIT(i) & cam_mask) {
					EXPECT_EQ(hb_cam_start(i), RET_OK);
				}
			}
			for (int j = 0; j < 50; j++) {
				for (uint32_t i = 0; i < MAX_PIPE; i++) {
					if (BIT(i) & pipe_mask) {
						test_api_info("loop j=%d", j);
						ret = hb_vio_get_data(i, HB_VIO_PYM_DATA_V3, &pym_buf);
						if (ret == 0) {
							EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, &pym_buf),
								  HB_VIO_NO_ERR);
						} else {
							usleep(20000);
						}
					}
				}
			}

			for (uint32_t i = 0; i < MAX_PIPE; i++) {
				if (BIT(i) & cam_mask) {
					EXPECT_EQ(hb_cam_stop(i), RET_OK);
				}
				if (BIT(i) & pipe_mask) {
					EXPECT_EQ(hb_vio_stop_pipeline(i), HB_VIO_NO_ERR);
				}
			}
			EXPECT_EQ(hb_cam_deinit(cam_index), HB_VIO_NO_ERR);
			EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
		}
	}

	void api_test_vio_cam_run_pym_loops(const char *vio_cfg, uint32_t pipe_mask, const char *cam_cfg,
					    uint32_t cam_index, uint32_t cam_mask)
	{
		test_api_info("vio_cam_init_deinit test %u times...", get_loops);
		pym_buffer_v3_t pym_buf;
		int32_t ret = 0;
		for (int k = 0; k < (get_loops / 50 + 1); k++) {
			test_api_info("loop k=%d", k);
			EXPECT_EQ(hb_vio_init(vio_cfg), HB_VIO_NO_ERR);
			for (uint32_t i = 0; i < MAX_PIPE; i++) {
				if (BIT(i) & pipe_mask) {
					EXPECT_EQ(hb_vio_start_pipeline(i), HB_VIO_NO_ERR);
				}
			}
			for (int j = 0; j < 50; j++) {
				for (uint32_t i = 0; i < MAX_PIPE; i++) {
					if (BIT(i) & pipe_mask) {
						hb_vio_buffer_t src_buf;
						pym_buffer_v3_t pym_buf;
						test_api_info("loop j=%d", j);
						ret = hb_vio_get_data(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
						if (ret == 0) {
							EXPECT_EQ(hb_vio_run_pym(i, &src_buf), HB_VIO_NO_ERR);
							ret = hb_vio_get_data(i, HB_VIO_PYM_DATA_V3, &pym_buf);
							if (ret == 0) {
								EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3,
											     &pym_buf),
									  HB_VIO_NO_ERR);
							} else {
								usleep(20000);
							}
							EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_FEEDBACK_SRC_DATA,
										     &src_buf),
								  HB_VIO_NO_ERR);
						} else {
							usleep(20000);
						}
					}
				}
			}
			for (uint32_t i = 0; i < MAX_PIPE; i++) {
				if (BIT(i) & pipe_mask) {
					EXPECT_EQ(hb_vio_stop_pipeline(i), HB_VIO_NO_ERR);
				}
			}

			EXPECT_EQ(hb_vio_deinit(), HB_VIO_NO_ERR);
		}
	}
};

TEST_F(service_test_api_vio_loops_cimdma, api_test_vio_cam_init_deinit_cam_init_first)
{
	test_api_func_case("vio_cam_init_deinit_loops, api_test_vio_cam_init_deinit_cam_init_first");
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), -HB_VIO_INVALID_OPERATION);
	hb_cam_deinit(0);
}

TEST_F(service_test_api_vio_loops_cimdma, api_test_vio_cam_init_deinit_loops)
{
	test_api_func_case("vio_cam_init_deinit_loops, api_test_vio_cam_init_deinit_loops");
	api_test_vio_cam_init_deinit_loops(sensor_isp_pym_vpm, 1, sensor_isp_pym_hb_j6dev, 0, 1);
}

TEST_F(service_test_api_vio_loops_cimdma, api_test_vio_cam_start_stop_loops)
{
	test_api_func_case("vio_cam_init_deinit_loops, api_test_vio_cam_start_stop_loops");
	api_test_vio_cam_start_stop_loops(sensor_isp_pym_vpm, 1, sensor_isp_pym_hb_j6dev, 0, 1);
}

TEST_F(service_test_api_vio_loops_cimdma, api_test_vio_cam_init_deinit_start_stop_loops)
{
	test_api_func_case("vio_cam_init_deinit_loops, api_test_vio_cam_init_deinit_start_stop_loops");
	api_test_vio_cam_init_deinit_start_stop_loops(sensor_isp_pym_vpm, 1,
						      sensor_isp_pym_hb_j6dev, 0, 1);
}
TEST_F(service_test_api_vio_loops_cimdma, api_test_vio_cam_get_data_free_data_loops)
{
	test_api_func_case("vio_cam_init_deinit_loops, api_test_vio_cam_get_data_free_data_loops");
	api_test_vio_cam_get_free_data_loops(sensor_isp_pym_vpm, 1, sensor_isp_pym_hb_j6dev, 0,
					     1);
}

TEST_F(service_test_api_vio_loops_cimdma, api_test_vio_cam_run_pym_loops)
{
	test_api_func_case("vio_cam_init_deinit_loops, api_test_vio_cam_run_pym_loops");
	api_test_vio_cam_run_pym_loops(vio_cfg_pipe_1, 1, NULL, 0, 1);
}

}
}
}
