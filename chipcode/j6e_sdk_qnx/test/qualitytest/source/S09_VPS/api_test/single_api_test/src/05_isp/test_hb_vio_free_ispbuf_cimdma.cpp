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
class test_hb_vio_free_ispbuf_cimdma : public ::testing::Test {
    protected:
	test_hb_vio_free_ispbuf_cimdma()
	{
		// You can do set-up work for each test here.
	}
	~test_hb_vio_free_ispbuf_cimdma()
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

TEST_F(test_hb_vio_free_ispbuf_cimdma, free_isp_buf_HB_VIO_ISP_YUV_DATA)
{
	test_api_func_case("hb_vio_free_ispbuf on isp, free_isp_buf_HB_VIO_ISP_YUV_DATA");
	api_test_with_cimdma_isp(VIO_START, cimdma_isp0_ddr_pym0, 1, cam_cfg_file, cam_index, 1, YUV_2160P);
}

TEST_F(test_hb_vio_free_ispbuf_cimdma, free_isp_buf_HB_VIO_ISP_RAW_DATA)
{
	test_api_func_case("hb_vio_free_ispbuf on isp, free_isp_buf_HB_VIO_ISP_RAW_DATA");
	api_test_with_cimdma_isp(VIO_START, cimdma_isp0_raw_out, 1, cam_cfg_file, cam_index, 1, RAW_4K);
}

}
}
}