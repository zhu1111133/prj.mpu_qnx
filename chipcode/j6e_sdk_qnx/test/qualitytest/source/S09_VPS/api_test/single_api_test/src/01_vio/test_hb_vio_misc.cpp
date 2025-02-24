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
class test_hb_vio_misc : public ::testing::Test {
    protected:
	test_hb_vio_misc()
	{
		// You can do set-up work for each test here.
	}
	~test_hb_vio_misc()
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

// Tests that the test_hb_vio_misc
TEST_F(test_hb_vio_misc, hb_vio_run_raw)
{
	int32_t ret = 0;
	int32_t tmp = 0;
	char *tmpaddr;
	uint64_t tmppaddr;
	hb_vio_buffer_t buf = { 0 };

	test_api_func_case("hb_vio_run_raw");
	hb_vio_buffer_t feedback_src = { 0 };
	EXPECT_EQ(hb_vio_run_raw(0, &feedback_src, 0), -HB_VIO_PIPELINE_NULL_POINTER);
	EXPECT_EQ(hb_vio_init(vio_cfg_pipes_1_ddr_isp_1080p), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_run_raw(0, &feedback_src, 0), -HB_VIO_INVALID_OPERATION);
	hb_vio_start_pipeline(0);

	EXPECT_EQ(hb_vio_get_data(0, HB_VIO_SIF_FEEDBACK_SRC_DATA, &feedback_src), HB_VIO_NO_ERR);
	feedback_src.img_info.frame_id = (uint32_t)-1;
	ret = hb_vio_run_raw(0, &feedback_src, 1000);
	test_api_func_case("hb_vio_run_raw, ret = %d", ret);
	ret = hb_vio_get_data(0, HB_VIO_ISP_YUV_DATA, &buf);
	test_api_func_case("hb_vio_run_raw, ret = %d", ret);
	ret = hb_vio_free_ispbuf(0, &buf);
	test_api_func_case("hb_vio_run_raw, ret = %d", ret);

	EXPECT_EQ(hb_vio_get_data(0, HB_VIO_SIF_FEEDBACK_SRC_DATA, &feedback_src), HB_VIO_NO_ERR);
	test_api_func_case("hb_vio_run_raw, img_format = %d", feedback_src.img_info.img_format);
	tmp = feedback_src.img_info.img_format;
	feedback_src.img_info.img_format = -1;
	EXPECT_EQ(hb_vio_run_raw(0, &feedback_src, 1000), -HB_VIO_ISP_ILLEGAL_PARAM);
	feedback_src.img_info.img_format = tmp;
	EXPECT_EQ(hb_vio_run_raw(0, &feedback_src, 1000), HB_VIO_NO_ERR);
	test_api_func_case("hb_vio_run_raw, ret = %d", ret);
	ret = hb_vio_get_data(0, HB_VIO_ISP_YUV_DATA, &buf);
	test_api_func_case("hb_vio_run_raw, ret = %d", ret);
	ret = hb_vio_free_ispbuf(0, &buf);
	test_api_func_case("hb_vio_run_raw, ret = %d", ret);

	EXPECT_EQ(hb_vio_get_data(0, HB_VIO_SIF_FEEDBACK_SRC_DATA, &feedback_src), HB_VIO_NO_ERR);
	test_api_func_case("hb_vio_run_raw, width = %d", feedback_src.img_addr.width);
	feedback_src.img_addr.stride_size += 1u;
	EXPECT_EQ(hb_vio_run_raw(0, &feedback_src, 1000), -HB_VIO_ISP_ILLEGAL_PARAM);
	feedback_src.img_addr.stride_size -= 1u;
	feedback_src.img_addr.width += 1u;
	EXPECT_EQ(hb_vio_run_raw(0, &feedback_src, 1000), -HB_VIO_ISP_ILLEGAL_PARAM);
	feedback_src.img_addr.width -= 1u;
	feedback_src.img_addr.height += 1u;
	EXPECT_EQ(hb_vio_run_raw(0, &feedback_src, 1000), -HB_VIO_ISP_ILLEGAL_PARAM);
	feedback_src.img_addr.height -= 1u;
	tmpaddr = feedback_src.img_addr.addr[0];
	feedback_src.img_addr.addr[0] = NULL;
	EXPECT_EQ(hb_vio_run_raw(0, &feedback_src, 1000), -HB_VIO_RUN_INVALID_INPUT_BUF);
	feedback_src.img_addr.addr[0] = tmpaddr;

	tmppaddr = feedback_src.img_addr.paddr[0];
	feedback_src.img_addr.paddr[0] = 9;
	EXPECT_EQ(hb_vio_run_raw(0, &feedback_src, 1000), -HB_VIO_GET_HBMEM_BUFFER_FAIL);
	feedback_src.img_addr.paddr[0] = tmppaddr;
	EXPECT_EQ(hb_vio_run_raw(0, NULL, 1000), -HB_VIO_ISP_BUF_NULL);

	hb_vio_stop_pipeline(0);
	hb_vio_deinit();

	
	//cim ddr isp
	EXPECT_EQ(hb_vio_init(cimdma_isp0_ddr_pym0), HB_VIO_NO_ERR);
	hb_vio_start_pipeline(0);
	EXPECT_EQ(hb_vio_get_data(0, HB_VIO_SIF_FEEDBACK_SRC_DATA, &feedback_src), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_run_raw(0, &feedback_src, 1000), -HB_VIO_ISP_RPOCESS_FAIL);
	hb_vio_stop_pipeline(0);
	hb_vio_deinit();

	//cim otf isp
	EXPECT_EQ(hb_vio_init(cimdma_isp0_raw_out), HB_VIO_NO_ERR);
	hb_vio_start_pipeline(0);

	EXPECT_EQ(hb_vio_get_data(0, HB_VIO_SIF_FEEDBACK_SRC_DATA, &feedback_src), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_run_raw(0, &feedback_src, 1000), -HB_VIO_ISP_RPOCESS_FAIL);
	hb_vio_stop_pipeline(0);
	hb_vio_deinit();

	//ddr isp ddr normal
	EXPECT_EQ(hb_vio_init(vio_cfg_pipes_1_ddr_isp_1080p), HB_VIO_NO_ERR);
	hb_vio_start_pipeline(0);
	EXPECT_EQ(hb_vio_get_data(0, HB_VIO_SIF_FEEDBACK_SRC_DATA, &feedback_src), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_run_raw(0, &feedback_src, 1000), HB_VIO_NO_ERR);
	ret = hb_vio_get_data(0, HB_VIO_ISP_YUV_DATA, &buf);
	test_api_func_case("hb_vio_run_raw, ret = %d", ret);
	ret = hb_vio_free_ispbuf(0, &buf);
	test_api_func_case("hb_vio_run_raw, ret = %d", ret);
	hb_vio_stop_pipeline(0);
	hb_vio_deinit();
}

TEST_F(test_hb_vio_misc, hb_vio_pause_and_resume_bad_case)
{
	test_api_func_case("test_hb_vio_misc, hb_vio_pause_and_resume_bad_case");
	EXPECT_EQ(hb_vio_pause_pipeline(0), -HB_VIO_PIPELINE_NULL_POINTER);
	EXPECT_EQ(hb_vio_resume_pipeline(0), -HB_VIO_PIPELINE_NULL_POINTER);
	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);

	EXPECT_EQ(hb_vio_pause_pipeline(0), -HB_VIO_INVALID_OPERATION);
	EXPECT_EQ(hb_vio_resume_pipeline(0), -HB_VIO_INVALID_OPERATION);

	EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);

	EXPECT_EQ(hb_vio_pause_pipeline(1), -HB_VIO_PIPELINE_NULL_POINTER);
	EXPECT_EQ(hb_vio_pause_pipeline(24), -HB_VIO_PIPELINE_ID_INVALID);
	EXPECT_EQ(hb_vio_resume_pipeline(1), -HB_VIO_PIPELINE_NULL_POINTER);
	EXPECT_EQ(hb_vio_resume_pipeline(24), -HB_VIO_PIPELINE_ID_INVALID);
	EXPECT_EQ(hb_vio_resume_pipeline(0), -HB_VIO_INVALID_OPERATION);
	EXPECT_EQ(hb_vio_resume_pipeline(0), -HB_VIO_INVALID_OPERATION);

	EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_pause_pipeline(0), -HB_VIO_INVALID_OPERATION);
	EXPECT_EQ(hb_vio_resume_pipeline(0), -HB_VIO_INVALID_OPERATION);
	EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
	hb_vio_deinit();
	EXPECT_EQ(hb_vio_pause_pipeline(0), -HB_VIO_PIPELINE_NULL_POINTER);

	EXPECT_EQ(hb_vio_resume_pipeline(0), -HB_VIO_PIPELINE_NULL_POINTER);
}

TEST_F(test_hb_vio_misc, hb_vio_pause_and_resume)
{
	test_api_func_case("test_hb_vio_misc, hb_vio_pause_and_resume");

	EXPECT_EQ(hb_vio_init(sensor_isp_pym_vpm), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_init(0, sensor_isp_pym_hb_j6dev), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_start_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_start(0), HB_VIO_NO_ERR);

	EXPECT_EQ(hb_vio_pause_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_resume_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_resume_pipeline(0), -HB_VIO_INVALID_OPERATION);
	EXPECT_EQ(hb_vio_pause_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_pause_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_resume_pipeline(0), HB_VIO_NO_ERR);

	for (int32_t loop_count = 0; loop_count < 10; loop_count++) {
		EXPECT_EQ(hb_vio_pause_pipeline(0), HB_VIO_NO_ERR);
		EXPECT_EQ(hb_vio_resume_pipeline(0), HB_VIO_NO_ERR);
	}

	EXPECT_EQ(hb_cam_stop(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_vio_stop_pipeline(0), HB_VIO_NO_ERR);
	EXPECT_EQ(hb_cam_deinit(0), HB_VIO_NO_ERR);
	hb_vio_deinit();
}

}
}
}
