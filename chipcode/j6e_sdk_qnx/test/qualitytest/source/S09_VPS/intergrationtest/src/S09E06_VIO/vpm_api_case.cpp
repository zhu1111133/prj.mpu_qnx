#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>

#include "gtest/gtest.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "vpm_test.h"
#include "common_utils.h"
#include "hb_api_isp.h"
#include "hbn_api_isp.h"
#include "hb_mem_mgr.h"
#include "vapi_isp_case.h"
#include "hb_isp_internal.h"

#define vio_test_pr_fmt(fmt) "[VIO TEST VIO API TC]:[%s][%d]" fmt, __func__, __LINE__

#define api_test_hb_vio_init(x, y) TEST_F(x, y)
#define api_test_hb_vio_start_pipeline(x, y) TEST_F(x, y)
#define api_test_hb_vio_stop_pipeline(x, y) TEST_F(x, y)
#define api_test_hb_vio_get_param(x, y) TEST_F(x, y)
#define api_test_hb_vio_get_data(x, y) TEST_F(x, y)
#define api_test_hb_vio_get_data_conditional(x, y) TEST_F(x, y)
#define api_test_hb_vio_free_ispbuf(x, y) TEST_F(x, y)
#define api_test_hb_vio_free_pymbuf(x, y) TEST_F(x, y)
#define api_test_hb_vio_free_gdcbuf(x, y) TEST_F(x, y)
#define api_test_hb_vio_run_pym(x, y) TEST_F(x, y)
#define api_test_hb_vio_run_gdc(x, y) TEST_F(x, y)
#define api_test_hb_vio_run_gdc_opt(x, y) TEST_F(x, y)
#define api_test_hb_vio_run_gdc_adv(x, y) TEST_F(x, y)
#define api_test_hb_vio_run_gdc_adv_user(x, y) TEST_F(x, y)
#define api_test_hb_vio_gen_gdc_cfg(x, y) TEST_F(x, y)
#define api_test_hb_vio_set_gdc_cfg(x, y) TEST_F(x, y)
#define api_test_hb_vio_set_gdc_cfg_opt(x, y) TEST_F(x, y)
#define api_test_hb_vio_run_raw(x, y) TEST_F(x, y)
#define api_test_vpm_init_deinit_seq_one(x, y) TEST_F(x, y)
#define api_test_vpm_init_deinit_seq_two(x, y) TEST_F(x, y)
#define api_test_vpm_init_deinit_loop(x, y) TEST_F(x, y)
#define api_test_vpm_init_start_stop_deinit(x, y) TEST_F(x, y)
#define api_test_vpm_init_start_stop_deinit_loop(x, y) TEST_F(x, y)
#define api_test_vpm_init_start_stop_deinit_check(x, y) TEST_F(x, y)
#define api_test_vpm_init_start_stop_deinit_seq(x, y) TEST_F(x, y)
#define api_test_hb_vio_get_param_seq(x, y) TEST_F(x, y)
#define api_test_hb_vio_get_data_seq(x, y) TEST_F(x, y)
#define api_test_hb_vio_get_data_conditional_seq(x, y) TEST_F(x, y)
#define api_test_hb_vio_free_ispbuf_seq(x, y) TEST_F(x, y)
#define api_test_hb_vio_free_pymbuf_seq(x, y) TEST_F(x, y)
#define api_test_hb_vio_free_gdcbuf_seq(x, y) TEST_F(x, y)
#define api_test_hb_vio_run_pym_seq(x, y) TEST_F(x, y)
#define api_test_hb_vio_run_gdc_seq(x, y) TEST_F(x, y)
#define api_test_hb_vio_run_gdc_opt_seq(x, y) TEST_F(x, y)
#define api_test_hb_vio_run_gdc_adv_seq(x, y) TEST_F(x, y)
#define api_test_hb_vio_run_gdc_adv_user_seq(x, y) TEST_F(x, y)
#define api_test_hb_vio_set_gdc_cfg_seq(x, y) TEST_F(x, y)
#define api_test_hb_vio_set_gdc_cfg_opt_seq(x, y) TEST_F(x, y)
#define api_test_hb_vio_run_raw_seq(x, y) TEST_F(x, y)
#if 0
#define api_test_hb_cam_set_event_callback(x, y) TEST_F(x, y)
#endif

using namespace ::testing;

class VpmApiTest : public testing::Test {
    protected:
	virtual void SetUp()
	{
		std::cout << "SetUp VpmApiTest case" << std::endl;
		m_pipeid = 0;
	}

	virtual void TearDown()
	{
		std::cout << "TearDown VpmApiTest case" << std::endl;
	}

    public:
	uint32_t m_pipeid;
};

//static void vpm_data_cb_receive(uint32_t pipe_id, uint32_t info, void *data, void *userdata)
//{
//	vio_gtest_dbg("pipe_id(%u), callback type(%u) data receiverd.\n", pipe_id, info);
//	return;
//}

void event_callback(cam_event_t *fault_info)
{
	printf("event_callback test is %d,%d\n", fault_info->event_id, fault_info->module_id);
}

api_test_hb_vio_init(VpmApiTest, vpm_api_test_hb_vio_init)
{
	vio_gtest_info("Test case vpm_api_test :api_test_hb_vio_init\n");
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_vio_init(NULL), -HB_VIO_OPEN_CFG_FAIL);
}

api_test_hb_vio_start_pipeline(VpmApiTest, vpm_api_test_hb_vio_start_pipeline)
{
	uint32_t pipe_id = 0;
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_start_pipeline.\n");
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id + 1), -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_start_pipeline(-1), -HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_vio_start_pipeline(HB_VIO_PIPELINE_MAX), -HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_stop_pipeline(VpmApiTest, vpm_api_test_hb_vio_stop_pipeline)
{
	uint32_t pipe_id = 0;
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_start_pipeline.\n");
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id + 1), -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_stop_pipeline(-1), -HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_vio_stop_pipeline(HB_VIO_PIPELINE_MAX), -HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_get_param(VpmApiTest, vpm_api_test_hb_vio_get_param)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_get_param.\n");
	uint32_t pipe_id = 0;
	chn_img_info_t img_info;
	chn_img_info_t img_info_pym[HB_VIO_PYM_DS_LAYER];
	int32_t get_info = 0;
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_get_param(pipe_id + 1, HB_VIO_CALLBACK_ENABLE, &img_info), -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_get_param(-1, HB_VIO_CALLBACK_ENABLE, &img_info), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_get_param(HB_VIO_PIPELINE_MAX, HB_VIO_CALLBACK_ENABLE, &img_info),
		  -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_get_param(pipe_id, HB_VIO_INFO_MAX, &img_info), -HB_VIO_INVALID_INFO_TYPE);
	ASSERT_EQ(hb_vio_get_param(pipe_id, HB_VIO_PYM_V3_IMG_INFO, NULL), -HB_VIO_GET_INFO_NULL);
	ASSERT_EQ(hb_vio_get_param(pipe_id, HB_VIO_CALLBACK_ENABLE, &get_info), 0);
	ASSERT_EQ(hb_vio_get_param(pipe_id, HB_VIO_CALLBACK_DISABLE, &get_info), 0);
	ASSERT_EQ(hb_vio_get_param(pipe_id, HB_VIO_ISP_IMG_INFO, &img_info), 0);
	vio_gtest_info("isp img info %d,%d,%d,%d\n", img_info.buf_count, img_info.format, img_info.width,
		       img_info.height);
	ASSERT_EQ(hb_vio_get_param(pipe_id, HB_VIO_PYM_V3_IMG_INFO, &img_info_pym), 0);
	vio_gtest_info("pym v3 img info %d,%d,%d,%d\n", img_info_pym[0].buf_count, img_info_pym[0].format,
		       img_info_pym[0].width, img_info_pym[0].height);
	vio_gtest_info("pym v3 img info %d,%d,%d,%d\n", img_info_pym[1].buf_count, img_info_pym[1].format,
		       img_info_pym[1].width, img_info_pym[1].height);
	vio_gtest_info("pym v3 img info %d,%d,%d,%d\n", img_info_pym[2].buf_count, img_info_pym[2].format,
		       img_info_pym[2].width, img_info_pym[2].height);
	vio_gtest_info("pym v3 img info %d,%d,%d,%d\n", img_info_pym[3].buf_count, img_info_pym[3].format,
		       img_info_pym[3].width, img_info_pym[3].height);
	vio_gtest_info("pym v3 img info %d,%d,%d,%d\n", img_info_pym[4].buf_count, img_info_pym[4].format,
		       img_info_pym[4].width, img_info_pym[4].height);
	vio_gtest_info("pym v3 img info %d,%d,%d,%d\n", img_info_pym[5].buf_count, img_info_pym[5].format,
		       img_info_pym[5].width, img_info_pym[5].height);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_get_data(VpmApiTest, vpm_api_test_hb_vio_get_data)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_get_data.\n");
	uint32_t pipe_id = 0;
	pym_buffer_v3_t pym_buf;
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_get_data(pipe_id + 1, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_get_data(-1, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_get_data(HB_VIO_PIPELINE_MAX, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_DATA_TYPE_INVALID, &pym_buf), -HB_VIO_INVALID_DATATYPE);
	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_DATA_TYPE_MAX, &pym_buf), -HB_VIO_INVALID_DATATYPE);
	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_PYM_DATA_V3, NULL), -HB_VIO_GET_BUFFER_NULL_POINTER);
	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_GDC_DATA, NULL), -HB_VIO_GET_BUFFER_NULL_POINTER);
	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, NULL), -HB_VIO_GET_BUFFER_NULL_POINTER);
	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_GDC_FEEDBACK_SRC_DATA, NULL), -HB_VIO_GET_BUFFER_NULL_POINTER);
	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_SIF_FEEDBACK_SRC_DATA, NULL), -HB_VIO_GET_BUFFER_NULL_POINTER);
	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf), 0);
	ASSERT_EQ(hb_vio_free_pymbuf(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_get_data_conditional(VpmApiTest, vpm_api_test_hb_vio_get_data_conditional)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_get_data_conditional.\n");
	uint32_t pipe_id = 0;
	pym_buffer_v3_t pym_buf;
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_get_data_conditional(pipe_id + 1, HB_VIO_PYM_DATA_V3, &pym_buf, 0),
		  -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_get_data_conditional(-1, HB_VIO_PYM_DATA_V3, &pym_buf, 0), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_get_data_conditional(HB_VIO_PIPELINE_MAX, HB_VIO_PYM_DATA_V3, &pym_buf, 0),
		  -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_get_data_conditional(pipe_id, HB_VIO_DATA_TYPE_INVALID, &pym_buf, 0),
		  -HB_VIO_INVALID_DATATYPE);
	ASSERT_EQ(hb_vio_get_data_conditional(pipe_id, HB_VIO_DATA_TYPE_MAX, &pym_buf, 0), -HB_VIO_INVALID_DATATYPE);
	ASSERT_EQ(hb_vio_get_data_conditional(pipe_id, HB_VIO_PYM_DATA_V3, NULL, 0), -HB_VIO_PYM_BUF_NULL);
	ASSERT_EQ(hb_vio_get_data_conditional(pipe_id, HB_VIO_GDC_DATA, NULL, 0), -HB_VIO_INVALID_DATATYPE);
	ASSERT_EQ(hb_vio_get_data_conditional(pipe_id, HB_VIO_ISP_YUV_DATA, NULL, 0), -HB_VIO_INVALID_DATATYPE);
	ASSERT_EQ(hb_vio_get_data_conditional(pipe_id, HB_VIO_GDC_FEEDBACK_SRC_DATA, NULL, 0),
		  -HB_VIO_INVALID_DATATYPE);
	ASSERT_EQ(hb_vio_get_data_conditional(pipe_id, HB_VIO_SIF_FEEDBACK_SRC_DATA, NULL, 0),
		  -HB_VIO_INVALID_DATATYPE);
	ASSERT_EQ(hb_vio_get_data_conditional(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf, 0), 0);
	ASSERT_EQ(hb_vio_free_pymbuf(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_free_ispbuf(VpmApiTest, vpm_api_test_hb_vio_free_ispbuf)
{
	vio_gtest_info("Test case vpm_api_test : hb_vio_free_ispbuf.\n");
	uint32_t pipe_id = 0;
	hb_vio_buffer_t isp_buf;
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_free_ispbuf(pipe_id + 1, &isp_buf), -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_free_ispbuf(-1, &isp_buf), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_free_ispbuf(HB_VIO_PIPELINE_MAX, &isp_buf), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_free_ispbuf(pipe_id, NULL), -HB_VIO_ISP_BUF_NULL);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_free_pymbuf(VpmApiTest, vpm_api_test_hb_vio_free_pymbuf)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_free_pymbuf.\n");
	uint32_t pipe_id = 0;
	pym_buffer_v3_t pym_buf = {0};
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_free_pymbuf(pipe_id + 1, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_free_pymbuf(-1, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_free_pymbuf(HB_VIO_PIPELINE_MAX, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_free_pymbuf(pipe_id, HB_VIO_PYM_DATA_V3, NULL), -HB_VIO_PYM_BUF_NULL);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_free_gdcbuf(VpmApiTest, vpm_api_test_hb_vio_free_gdcbuf)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_free_gdcbuf.\n");
	uint32_t pipe_id = 0;
	hb_vio_buffer_t gdc_buf = {0};
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_free_gdcbuf(pipe_id + 1, &gdc_buf), -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_free_gdcbuf(-1, &gdc_buf), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_free_gdcbuf(HB_VIO_PIPELINE_MAX, &gdc_buf), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_free_gdcbuf(pipe_id, NULL), -HB_VIO_GDC_BUF_NULL);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_run_pym(VpmApiTest, vpm_api_test_hb_vio_run_pym)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_run_pym.\n");

	uint32_t pipe_id = 0;
	hb_vio_buffer_t pym_src_buf = {0};
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_run_pym(pipe_id + 1, &pym_src_buf), -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_run_pym(-1, &pym_src_buf), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_run_pym(HB_VIO_PIPELINE_MAX, &pym_src_buf), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_run_pym(pipe_id, NULL), -HB_VIO_PYM_BUF_NULL);
	hb_vio_buffer_t feedback_src = {0};
	feedback_src.img_info.buf_index = -1;
	ASSERT_EQ(hb_vio_run_pym(pipe_id, &feedback_src), -HB_VIO_RUN_INVALID_INPUT_BUF);
	feedback_src.img_info.pipeline_id = HB_VIO_PIPELINE_MAX;
	ASSERT_EQ(hb_vio_run_pym(pipe_id, &feedback_src), -HB_VIO_RUN_INVALID_INPUT_BUF);
	feedback_src.img_info.data_type = HB_VIO_DATA_TYPE_MAX;
	ASSERT_EQ(hb_vio_run_pym(pipe_id, &feedback_src), -HB_VIO_RUN_INVALID_INPUT_BUF);
	feedback_src.img_addr.paddr[0] = 0;
	ASSERT_EQ(hb_vio_run_pym(pipe_id, &feedback_src), -HB_VIO_RUN_INVALID_INPUT_BUF);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_run_gdc(VpmApiTest, vpm_api_test_hb_vio_run_gdc)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_run_gdc.\n");
	uint32_t pipe_id = 0;
	hb_vio_buffer_t gdc_src_buf;
	hb_vio_buffer_t gdc_dst_buf;
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_run_gdc(pipe_id + 1, &gdc_src_buf, &gdc_dst_buf, 0), -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_run_gdc(-1, &gdc_src_buf, &gdc_dst_buf, 0), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_run_gdc(HB_VIO_PIPELINE_MAX, &gdc_src_buf, &gdc_dst_buf, 0), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_run_gdc(pipe_id, NULL, &gdc_dst_buf, 0), -HB_VIO_GDC_RUN_SRC_BUF_NULL);
	ASSERT_EQ(hb_vio_run_gdc(pipe_id, &gdc_src_buf, NULL, 0), -HB_VIO_GDC_RUN_DST_BUF_NULL);
	ASSERT_EQ(hb_vio_run_gdc(pipe_id, &gdc_src_buf, &gdc_dst_buf, 1), -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc(pipe_id, &gdc_src_buf, &gdc_dst_buf, 91), -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc(pipe_id, &gdc_src_buf, &gdc_dst_buf, 181), -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc(pipe_id, &gdc_src_buf, &gdc_dst_buf, 271), -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc(pipe_id, &gdc_src_buf, &gdc_dst_buf, -1), -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc(pipe_id, &gdc_src_buf, &gdc_dst_buf, 89), -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc(pipe_id, &gdc_src_buf, &gdc_dst_buf, 179), -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc(pipe_id, &gdc_src_buf, &gdc_dst_buf, 269), -HB_VIO_GDC_RUN_INVALID_DEGREE);
	gdc_src_buf.img_info.buf_index = 0;
	gdc_src_buf.img_info.pipeline_id = 0;
	gdc_src_buf.img_info.data_type = HB_VIO_GDC_DATA;
	gdc_src_buf.img_addr.paddr[0] = 1;

	ASSERT_EQ(hb_vio_run_gdc(pipe_id, &gdc_src_buf, &gdc_dst_buf, 0), -HB_VIO_GDC_NULL_POINTER);
	hb_vio_buffer_t feedback_src;
	feedback_src.img_info.buf_index = -1;
	ASSERT_EQ(hb_vio_run_gdc(pipe_id, &feedback_src, &gdc_dst_buf, 0), -HB_VIO_RUN_INVALID_INPUT_BUF);
	feedback_src.img_info.pipeline_id = HB_VIO_PIPELINE_MAX;
	ASSERT_EQ(hb_vio_run_gdc(pipe_id, &feedback_src, &gdc_dst_buf, 0), -HB_VIO_RUN_INVALID_INPUT_BUF);
	feedback_src.img_info.data_type = HB_VIO_DATA_TYPE_MAX;
	ASSERT_EQ(hb_vio_run_gdc(pipe_id, &feedback_src, &gdc_dst_buf, 0), -HB_VIO_RUN_INVALID_INPUT_BUF);
	feedback_src.img_addr.paddr[0] = 0;
	ASSERT_EQ(hb_vio_run_gdc(pipe_id, &feedback_src, &gdc_dst_buf, 0), -HB_VIO_RUN_INVALID_INPUT_BUF);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_run_gdc_opt(VpmApiTest, vpm_api_test_hb_vio_run_gdc_opt)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_run_gdc_opt.\n");

	uint32_t pipe_id = 0;
	hb_vio_buffer_t gdc_src_buf;
	hb_vio_buffer_t gdc_dst_buf;
	uint32_t gdc_id = 0;

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id + 1, gdc_id, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_run_gdc_opt(-1, gdc_id, &gdc_src_buf, &gdc_dst_buf, 0), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_run_gdc_opt(HB_VIO_PIPELINE_MAX, gdc_id, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_PIPELINE_ID_INVALID);

	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, gdc_id, NULL, &gdc_dst_buf, 0), -HB_VIO_GDC_RUN_SRC_BUF_NULL);
	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, gdc_id, &gdc_src_buf, NULL, 0), -HB_VIO_GDC_RUN_DST_BUF_NULL);

	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, gdc_id, &gdc_src_buf, &gdc_dst_buf, 1), -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, gdc_id, &gdc_src_buf, &gdc_dst_buf, 91), -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, gdc_id, &gdc_src_buf, &gdc_dst_buf, 181), -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, gdc_id, &gdc_src_buf, &gdc_dst_buf, 271), -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, gdc_id, &gdc_src_buf, &gdc_dst_buf, -1), -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, gdc_id, &gdc_src_buf, &gdc_dst_buf, 89), -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, gdc_id, &gdc_src_buf, &gdc_dst_buf, 179), -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, gdc_id, &gdc_src_buf, &gdc_dst_buf, 269), -HB_VIO_GDC_RUN_INVALID_DEGREE);

	gdc_id = -1;
	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, gdc_id, &gdc_src_buf, &gdc_dst_buf, 0), -HB_VIO_GDC_INVALID_HW_ID);
	gdc_id = 2;
	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, gdc_id, &gdc_src_buf, &gdc_dst_buf, 0), -HB_VIO_GDC_INVALID_HW_ID);
	gdc_id = 0;

	gdc_src_buf.img_info.buf_index = 0;
	gdc_src_buf.img_info.pipeline_id = 0;
	gdc_src_buf.img_info.data_type = HB_VIO_GDC_DATA;
	gdc_src_buf.img_addr.paddr[0] = 1;
	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, gdc_id, &gdc_src_buf, &gdc_dst_buf, 0), -HB_VIO_GDC_NULL_POINTER);

	hb_vio_buffer_t feedback_src;
	feedback_src.img_info.buf_index = -1;
	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, gdc_id, &feedback_src, &gdc_dst_buf, 0), -HB_VIO_RUN_INVALID_INPUT_BUF);
	feedback_src.img_info.pipeline_id = HB_VIO_PIPELINE_MAX;
	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, gdc_id, &feedback_src, &gdc_dst_buf, 0), -HB_VIO_RUN_INVALID_INPUT_BUF);
	feedback_src.img_info.data_type = HB_VIO_DATA_TYPE_MAX;
	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, gdc_id, &feedback_src, &gdc_dst_buf, 0), -HB_VIO_RUN_INVALID_INPUT_BUF);
	feedback_src.img_addr.paddr[0] = 0;
	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, gdc_id, &feedback_src, &gdc_dst_buf, 0), -HB_VIO_RUN_INVALID_INPUT_BUF);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_run_gdc_adv(VpmApiTest, vpm_api_test_hb_vio_run_gdc_adv)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_run_gdc_adv.\n");

	uint32_t pipe_id = 0;
	hb_vio_buffer_t gdc_src_buf = {0};
	hb_vio_buffer_t gdc_dst_buf;
	uint32_t gdc_id = 0;
	gdc_config_t gdc_cfg = {0};

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id + 1, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_run_gdc_adv(-1, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_run_gdc_adv(HB_VIO_PIPELINE_MAX, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_PIPELINE_ID_INVALID);

	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, NULL, &gdc_dst_buf, 0), -HB_VIO_GDC_RUN_SRC_BUF_NULL);
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, NULL, 0), -HB_VIO_GDC_RUN_DST_BUF_NULL);

	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 1),
		  -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 91),
		  -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 181),
		  -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 271),
		  -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, -1),
		  -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 89),
		  -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 179),
		  -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 269),
		  -HB_VIO_GDC_RUN_INVALID_DEGREE);

	gdc_id = -1;
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_GDC_INVALID_HW_ID);
	gdc_id = 2;
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_GDC_INVALID_HW_ID);

	gdc_id = 0;
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, NULL, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_GDC_RUN_ADV_CFG_NULL);
	gdc_id = 0;
	gdc_src_buf.img_info.buf_index = 0;
	gdc_src_buf.img_info.pipeline_id = 0;
	gdc_src_buf.img_info.data_type = HB_VIO_GDC_DATA;
	gdc_src_buf.img_addr.paddr[0] = 1;
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_GDC_NULL_POINTER);

	hb_vio_buffer_t feedback_src = {0};
	feedback_src.img_info.buf_index = -1;
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &feedback_src, &gdc_dst_buf, 0),
		  -HB_VIO_RUN_INVALID_INPUT_BUF);

	feedback_src.img_info.pipeline_id = HB_VIO_PIPELINE_MAX;
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &feedback_src, &gdc_dst_buf, 0),
		  -HB_VIO_RUN_INVALID_INPUT_BUF);

	feedback_src.img_info.data_type = HB_VIO_DATA_TYPE_MAX;
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &feedback_src, &gdc_dst_buf, 0),
		  -HB_VIO_RUN_INVALID_INPUT_BUF);

	feedback_src.img_addr.paddr[0] = 0;
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &feedback_src, &gdc_dst_buf, 0),
		  -HB_VIO_RUN_INVALID_INPUT_BUF);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_run_gdc_adv_user(VpmApiTest, vpm_api_test_hb_vio_run_gdc_adv_user)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_run_gdc_adv_user.\n");

	uint32_t pipe_id = 0;
	hb_vio_buffer_t gdc_src_buf;
	hb_vio_buffer_t gdc_dst_buf;
	uint32_t gdc_id = 0;
	gdc_config_t gdc_cfg = {0};

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id + 1, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_run_gdc_adv_user(-1, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_run_gdc_adv_user(HB_VIO_PIPELINE_MAX, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_PIPELINE_ID_INVALID);

	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, &gdc_cfg, NULL, &gdc_dst_buf, 0),
		  -HB_VIO_GDC_RUN_SRC_BUF_NULL);
	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, NULL, 0),
		  -HB_VIO_GDC_RUN_DST_BUF_NULL);

	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 1),
		  -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 91),
		  -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 181),
		  -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 271),
		  -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, -1),
		  -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 89),
		  -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 179),
		  -HB_VIO_GDC_RUN_INVALID_DEGREE);
	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 269),
		  -HB_VIO_GDC_RUN_INVALID_DEGREE);

	gdc_id = -1;
	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_GDC_INVALID_HW_ID);
	gdc_id = 2;
	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_GDC_INVALID_HW_ID);

	gdc_id = 0;
	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, NULL, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_GDC_RUN_ADV_CFG_NULL);
	gdc_id = 0;
	gdc_src_buf.img_info.buf_index = 0;
	gdc_src_buf.img_info.pipeline_id = 0;
	gdc_src_buf.img_info.data_type = HB_VIO_GDC_DATA;
	gdc_src_buf.img_addr.paddr[0] = 1;
	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_GDC_NULL_POINTER);

	hb_vio_buffer_t feedback_src;
	feedback_src.img_info.buf_index = -1;
	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, &gdc_cfg, &feedback_src, &gdc_dst_buf, 0),
		  -HB_VIO_RUN_INVALID_INPUT_BUF);

	feedback_src.img_info.pipeline_id = HB_VIO_PIPELINE_MAX;
	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, &gdc_cfg, &feedback_src, &gdc_dst_buf, 0),
		  -HB_VIO_RUN_INVALID_INPUT_BUF);

	feedback_src.img_info.data_type = HB_VIO_DATA_TYPE_MAX;
	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, &gdc_cfg, &feedback_src, &gdc_dst_buf, 0),
		  -HB_VIO_RUN_INVALID_INPUT_BUF);

	feedback_src.img_addr.paddr[0] = 0;
	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, &gdc_cfg, &feedback_src, &gdc_dst_buf, 0),
		  -HB_VIO_RUN_INVALID_INPUT_BUF);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_gen_gdc_cfg(VpmApiTest, vpm_api_test_hb_vio_gen_gdc_cfg)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_gen_gdc_cfg.\n");

	uint32_t pipe_id = 0;
	param_t gdc_parm;
	window_t wnds;
	uint32_t wnd_num = 0;
	void *cfg_buf;
	uint64_t cfg_size;

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_gen_gdc_cfg(NULL, &wnds, wnd_num, &cfg_buf, &cfg_size), -HB_VIO_GDC_GEN_INVALID_PARAMETER);
	ASSERT_EQ(hb_vio_gen_gdc_cfg(&gdc_parm, NULL, wnd_num, &cfg_buf, &cfg_size), -HB_VIO_GDC_GEN_INVALID_PARAMETER);
	ASSERT_EQ(hb_vio_gen_gdc_cfg(&gdc_parm, &wnds, wnd_num, NULL, &cfg_size), -HB_VIO_GDC_GEN_INVALID_PARAMETER);
	ASSERT_EQ(hb_vio_gen_gdc_cfg(&gdc_parm, &wnds, wnd_num, &cfg_buf, NULL), -HB_VIO_GDC_GEN_INVALID_PARAMETER);

	gdc_parm.format = FMT_UNKNOWN;
	ASSERT_EQ(hb_vio_gen_gdc_cfg(&gdc_parm, &wnds, wnd_num, &cfg_buf, &cfg_size),
		  -HB_VIO_GDC_GEN_INVALID_PARAMETER);
	gdc_parm.format = FMT_GDC_MAX;
	ASSERT_EQ(hb_vio_gen_gdc_cfg(&gdc_parm, &wnds, wnd_num, &cfg_buf, &cfg_size),
		  -HB_VIO_GDC_GEN_INVALID_PARAMETER);

	gdc_parm.in.h = 0;
	ASSERT_EQ(hb_vio_gen_gdc_cfg(&gdc_parm, &wnds, wnd_num, &cfg_buf, &cfg_size),
		  -HB_VIO_GDC_GEN_INVALID_PARAMETER);
	gdc_parm.out.h = 0;
	ASSERT_EQ(hb_vio_gen_gdc_cfg(&gdc_parm, &wnds, wnd_num, &cfg_buf, &cfg_size),
		  -HB_VIO_GDC_GEN_INVALID_PARAMETER);
	gdc_parm.in.w = 0;
	ASSERT_EQ(hb_vio_gen_gdc_cfg(&gdc_parm, &wnds, wnd_num, &cfg_buf, &cfg_size),
		  -HB_VIO_GDC_GEN_INVALID_PARAMETER);
	gdc_parm.out.w = 0;
	ASSERT_EQ(hb_vio_gen_gdc_cfg(&gdc_parm, &wnds, wnd_num, &cfg_buf, &cfg_size),
		  -HB_VIO_GDC_GEN_INVALID_PARAMETER);
	wnds.transform = CUSTOM;
	wnds.custom.points = NULL;

	gdc_parm.format = FMT_PLANAR_420;
	gdc_parm.out.h = 1;
	gdc_parm.in.w = 10;
	gdc_parm.out.w = 1;
	gdc_parm.in.h = 1080;
	wnd_num = 0;
	ASSERT_EQ(hb_vio_gen_gdc_cfg(&gdc_parm, &wnds, wnd_num, &cfg_buf, &cfg_size),
		  -HB_VIO_GDC_GEN_INVALID_PARAMETER);
	wnd_num = 1;
	ASSERT_EQ(hb_vio_gen_gdc_cfg(&gdc_parm, &wnds, wnd_num, &cfg_buf, &cfg_size),
		  -HB_VIO_GDC_GEN_INVALID_PARAMETER);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_set_gdc_cfg(VpmApiTest, vpm_api_test_hb_vio_set_gdc_cfg)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_set_gdc_cfg.\n");
	uint32_t pipe_id = 0;
	uint32_t cfg_buf = 0;
	uint64_t cfg_size = 0;

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_vio_set_gdc_cfg(pipe_id + 1, &cfg_buf, cfg_size), -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_set_gdc_cfg(-1, &cfg_buf, cfg_size), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_set_gdc_cfg(HB_VIO_PIPELINE_MAX, &cfg_buf, cfg_size), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_set_gdc_cfg(pipe_id, NULL, cfg_size), -HB_VIO_GDC_SET_CFG_NULL);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_set_gdc_cfg_opt(VpmApiTest, vpm_api_test_hb_vio_set_gdc_cfg_opt)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_set_gdc_cfg_opt.\n");
	uint32_t pipe_id = 0;
	uint32_t cfg_buf;
	uint64_t cfg_size = 0;
	uint32_t gdc_id = 0;

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_vio_set_gdc_cfg_opt(pipe_id + 1, gdc_id, &cfg_buf, cfg_size), -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_set_gdc_cfg_opt(-1, gdc_id, &cfg_buf, cfg_size), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_set_gdc_cfg_opt(HB_VIO_PIPELINE_MAX, gdc_id, &cfg_buf, cfg_size), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_set_gdc_cfg_opt(pipe_id, gdc_id, NULL, cfg_size), -HB_VIO_GDC_SET_CFG_NULL);

	gdc_id = -1;
	ASSERT_EQ(hb_vio_set_gdc_cfg_opt(pipe_id, gdc_id, &cfg_buf, cfg_size), -HB_VIO_GDC_INVALID_HW_ID);
	gdc_id = 2;
	ASSERT_EQ(hb_vio_set_gdc_cfg_opt(pipe_id, gdc_id, &cfg_buf, cfg_size), -HB_VIO_GDC_INVALID_HW_ID);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_run_raw(VpmApiTest, vpm_api_test_hb_vio_run_raw)
{
	vio_gtest_dbg("Test case vpm_api_test : api_test_hb_vio_run_raw.\n");

	hb_vio_buffer_t feedback_src;
	uint32_t pipe_id = 0;
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	ASSERT_EQ(hb_vio_run_raw(pipe_id + 1, &feedback_src, 1000), -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_run_raw(-1, &feedback_src, 1000), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_run_raw(HB_VIO_PIPELINE_MAX, &feedback_src, 1000), -HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_run_raw(pipe_id, NULL, 1000), -HB_VIO_ISP_BUF_NULL);

	feedback_src.img_info.buf_index = -1;
	ASSERT_EQ(hb_vio_run_raw(pipe_id, &feedback_src, 1000), -HB_VIO_RUN_INVALID_INPUT_BUF);
	feedback_src.img_info.pipeline_id = HB_VIO_PIPELINE_MAX;
	ASSERT_EQ(hb_vio_run_raw(pipe_id, &feedback_src, 1000), -HB_VIO_RUN_INVALID_INPUT_BUF);
	feedback_src.img_info.data_type = HB_VIO_DATA_TYPE_MAX;
	ASSERT_EQ(hb_vio_run_raw(pipe_id, &feedback_src, 1000), -HB_VIO_RUN_INVALID_INPUT_BUF);
	feedback_src.img_addr.paddr[0] = 0;
	ASSERT_EQ(hb_vio_run_raw(pipe_id, &feedback_src, 1000), -HB_VIO_RUN_INVALID_INPUT_BUF);

	ASSERT_EQ(hb_vio_deinit(), 0);
}

#if 0
api_test_hb_isp_get_ae_info(VpmApiTest, api_test_hb_isp_get_ae_info)
{
	vio_gtest_dbg("Test case vpm_api_test : api_test_hb_isp_get_ae_info.\n");

	uint32_t pipe_id = 0;
    ae_info_t ae_info;
	ASSERT_EQ(hb_isp_get_ae_info(0, &ae_info),-HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_isp_get_ae_info(0, &ae_info),-HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_isp_get_ae_info(-1, &ae_info),-HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_isp_get_ae_info(HB_VIO_PIPELINE_MAX, &ae_info),-HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_isp_get_ae_info(0, NULL),-HB_VIO_ISP_NULL_POINTER);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_isp_get_ae_info(0, &ae_info),-HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_isp_get_ae_info(0, &ae_info),-HB_VIO_PIPELINE_NULL_POINTER);

}

api_test_hb_isp_get_awb_info(VpmApiTest, api_test_hb_isp_get_awb_info)
{
	vio_gtest_dbg("Test case vpm_api_test : api_test_hb_isp_get_awb_info.\n");

	uint32_t pipe_id = 0;
    awb_info_t awb_info;
	ASSERT_EQ(hb_isp_get_awb_info(0, &awb_info),-HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_isp_get_awb_info(0, &awb_info),-HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_isp_get_awb_info(-1, &awb_info),-HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_isp_get_awb_info(HB_VIO_PIPELINE_MAX, &awb_info),-HB_VIO_PIPELINE_ID_INVALID);
	ASSERT_EQ(hb_isp_get_awb_info(0, NULL),-HB_VIO_ISP_NULL_POINTER);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_isp_get_awb_info(0, &awb_info),-HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_isp_get_awb_info(0, &awb_info),-HB_VIO_PIPELINE_NULL_POINTER);

}
#endif

api_test_vpm_init_deinit_seq_one(VpmApiTest, vpm_api_test_vpm_init_deinit_seq_one)
{
	vio_gtest_dbg("Test case vpm_api_test : vpm_init_deinit.\n");
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_vio_deinit(), -HB_VIO_INVALID_OPERATION);
}

api_test_vpm_init_deinit_seq_two(VpmApiTest, vpm_api_test_vpm_init_deinit_seq_two)
{
	vio_gtest_dbg("Test case vpm_api_test : vpm_init_deinit_seq.\n");
	ASSERT_EQ(hb_vio_deinit(), -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_vpm_init_deinit_loop(VpmApiTest, vpm_api_test_vpm_init_deinit_loop)
{
	for (int i = 0; i < 100; i++) {
		vio_gtest_dbg("Test case vpm_api_test : "
			      "vpm_init_deinit_loop %d in total %d.\n",
			      i, 100);
		ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
		ASSERT_EQ(hb_vio_deinit(), 0);
	}
}

api_test_vpm_init_start_stop_deinit(VpmApiTest, vpm_api_test_vpm_init_start_stop_deinit)
{
	uint32_t pipe_id = 0;
	vio_gtest_dbg("Test case vpm_api_test : vpm_init_start_stop_deinit.\n");
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_vpm_init_start_stop_deinit_loop(VpmApiTest, vpm_api_test_vpm_init_start_stop_deinit_loop)
{
	uint32_t pipe_id = 0;
	for (int i = 0; i < 100; i++) {
		vio_gtest_dbg("--- Test case vpm_api_test : vpm_init_start_stop_deinit_loop"
			      "%d in total %d.\n",
			      i, 100);
		ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
		ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
		ASSERT_EQ(hb_vio_deinit(), 0);
	}
}

api_test_vpm_init_start_stop_deinit_check(VpmApiTest, vpm_api_test_vpm_init_start_stop_deinit_check)
{
	uint32_t pipe_id = 0;
	vio_gtest_dbg("Test case vpm_api_test : vpm_init_start_stop_deinit_check.\n");
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_start_pipeline(HB_VIO_PIPELINE_MAX), -HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_vio_start_pipeline(-1), -HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(HB_VIO_PIPELINE_MAX), -HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_vio_stop_pipeline(-1), -HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_vpm_init_start_stop_deinit_seq(VpmApiTest, vpm_api_test_vpm_init_start_stop_deinit_seq)
{
	uint32_t pipe_id = 0;
	vio_gtest_dbg("Test case vpm_api_test vpm_init_start_stop_deinit_seq.\n");
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_get_param_seq(VpmApiTest, vpm_api_test_hb_vio_get_param_seq)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_get_param_seq.\n");
	uint32_t pipe_id = 0;
	chn_img_info_t img_info;
	ASSERT_EQ(hb_vio_get_param(pipe_id, HB_VIO_CALLBACK_ENABLE, &img_info), -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_get_param(pipe_id, HB_VIO_CALLBACK_ENABLE, &img_info), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_vio_get_param(pipe_id, HB_VIO_CALLBACK_ENABLE, &img_info), -HB_VIO_PIPELINE_NULL_POINTER);
}

api_test_hb_vio_get_data_seq(VpmApiTest, vpm_api_test_hb_vio_get_data_seq)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_get_data_seq.\n");

	uint32_t pipe_id = 0;
	pym_buffer_v3_t pym_buf;

	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_PIPELINE_NULL_POINTER);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_INVALID_OPERATION);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_INVALID_OPERATION);

	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_get_data_conditional_seq(VpmApiTest, vpm_api_test_hb_vio_get_data_conditional_seq)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_get_data_conditional_seq.\n");

	uint32_t pipe_id = 0;
	pym_buffer_v3_t pym_buf;
	ASSERT_EQ(hb_vio_get_data_conditional(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf, 0), -HB_VIO_PIPELINE_NULL_POINTER);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_get_data_conditional(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf, 0), -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_get_data_conditional(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf, 0), -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_vio_get_data_conditional(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf, 0), -HB_VIO_PIPELINE_NULL_POINTER);
}

api_test_hb_vio_free_ispbuf_seq(VpmApiTest, vpm_api_test_hb_vio_free_ispbuf_seq)
{
	vio_gtest_info("Test case vpm_api_test : hb_vio_free_ispbuf_seq.\n");

	uint32_t pipe_id = 0;
	hb_vio_buffer_t isp_buf;
	ASSERT_EQ(hb_vio_free_ispbuf(pipe_id, &isp_buf), -HB_VIO_PIPELINE_NULL_POINTER);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	ASSERT_EQ(hb_vio_deinit(), 0);

	ASSERT_EQ(hb_vio_free_ispbuf(pipe_id, &isp_buf), -HB_VIO_PIPELINE_NULL_POINTER);
}

api_test_hb_vio_free_pymbuf_seq(VpmApiTest, vpm_api_test_hb_vio_free_pymbuf_seq)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_free_pymbuf_seq.\n");

	uint32_t pipe_id = 0;
	pym_buffer_v3_t pym_buf = {0};
	ASSERT_EQ(hb_vio_free_pymbuf(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_PIPELINE_NULL_POINTER);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	ASSERT_EQ(hb_vio_deinit(), 0);

	ASSERT_EQ(hb_vio_free_pymbuf(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_PIPELINE_NULL_POINTER);
}

api_test_hb_vio_free_gdcbuf_seq(VpmApiTest, vpm_api_test_hb_vio_free_gdcbuf_seq)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_free_gdcbuf_seq.\n");

	uint32_t pipe_id = 0;
	hb_vio_buffer_t gdc_buf= {0};
	ASSERT_EQ(hb_vio_free_gdcbuf(pipe_id + 1, &gdc_buf), -HB_VIO_PIPELINE_NULL_POINTER);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_vio_free_gdcbuf(pipe_id + 1, &gdc_buf), -HB_VIO_PIPELINE_NULL_POINTER);
}

api_test_hb_vio_run_pym_seq(VpmApiTest, vpm_api_test_hb_vio_run_pym_seq)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_run_pym_seq.\n");

	uint32_t pipe_id = 0;
	hb_vio_buffer_t pym_src_buf = {0};
	ASSERT_EQ(hb_vio_run_pym(pipe_id, &pym_src_buf), -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_run_pym(pipe_id, &pym_src_buf), -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_run_pym(pipe_id, &pym_src_buf), -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_vio_run_pym(pipe_id, &pym_src_buf), -HB_VIO_PIPELINE_NULL_POINTER);
}

api_test_hb_vio_run_gdc_seq(VpmApiTest, vpm_api_test_hb_vio_run_gdc_seq)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_run_gdc_seq.\n");

	uint32_t pipe_id = 0;
	hb_vio_buffer_t gdc_src_buf;
	hb_vio_buffer_t gdc_dst_buf;
	ASSERT_EQ(hb_vio_run_gdc(pipe_id, &gdc_src_buf, &gdc_dst_buf, 0), -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_run_gdc(pipe_id, &gdc_src_buf, &gdc_dst_buf, 0), -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_vio_run_gdc(pipe_id, &gdc_src_buf, &gdc_dst_buf, 0), -HB_VIO_PIPELINE_NULL_POINTER);
}

api_test_hb_vio_run_gdc_opt_seq(VpmApiTest, vpm_api_test_hb_vio_run_gdc_opt_seq)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_run_gdc_opt_seq.\n");

	uint32_t pipe_id = 0;
	hb_vio_buffer_t gdc_src_buf;
	hb_vio_buffer_t gdc_dst_buf;
	uint32_t gdc_id = 0;
	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, gdc_id, &gdc_src_buf, &gdc_dst_buf, 0), -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, gdc_id, &gdc_src_buf, &gdc_dst_buf, 0), -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, gdc_id, &gdc_src_buf, &gdc_dst_buf, 0), -HB_VIO_PIPELINE_NULL_POINTER);
}

api_test_hb_vio_run_gdc_adv_seq(VpmApiTest, vpm_api_test_hb_vio_run_gdc_adv_seq)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_run_gdc_adv_seq.\n");

	uint32_t pipe_id = 0;
	hb_vio_buffer_t gdc_src_buf = {0};
	hb_vio_buffer_t gdc_dst_buf;
	uint32_t gdc_id = 0;
	gdc_config_t gdc_cfg = {0};
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_PIPELINE_NULL_POINTER);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_PIPELINE_NULL_POINTER);
}

api_test_hb_vio_run_gdc_adv_user_seq(VpmApiTest, vpm_api_test_hb_vio_run_gdc_adv_user_seq)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_run_gdc_adv_user_seq.\n");

	uint32_t pipe_id = 0;
	hb_vio_buffer_t gdc_src_buf;
	hb_vio_buffer_t gdc_dst_buf;
	uint32_t gdc_id = 0;
	gdc_config_t gdc_cfg = {0};
	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_PIPELINE_NULL_POINTER);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_PIPELINE_NULL_POINTER);
}

api_test_hb_vio_set_gdc_cfg_seq(VpmApiTest, vpm_api_test_hb_vio_set_gdc_cfg_seq)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_set_gdc_cfg_seq.\n");
	uint32_t pipe_id = 0;
	uint32_t cfg_buf;
	uint64_t cfg_size = 0;
	ASSERT_EQ(hb_vio_set_gdc_cfg(pipe_id, &cfg_buf, cfg_size), -HB_VIO_PIPELINE_NULL_POINTER);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_vio_set_gdc_cfg(pipe_id, &cfg_buf, cfg_size), -HB_VIO_PIPELINE_NULL_POINTER);
}

api_test_hb_vio_set_gdc_cfg_opt_seq(VpmApiTest, vpm_api_test_hb_vio_set_gdc_cfg_opt_seq)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_set_gdc_cfg_opt_seq.\n");
	uint32_t pipe_id = 0;
	uint32_t cfg_buf;
	uint64_t cfg_size = 0;
	uint32_t gdc_id = 0;
	ASSERT_EQ(hb_vio_set_gdc_cfg_opt(pipe_id, gdc_id, &cfg_buf, cfg_size), -HB_VIO_PIPELINE_NULL_POINTER);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_vio_set_gdc_cfg_opt(pipe_id, gdc_id, &cfg_buf, cfg_size), -HB_VIO_PIPELINE_NULL_POINTER);
}

api_test_hb_vio_run_raw_seq(VpmApiTest, vpm_api_test_hb_vio_run_raw_seq)
{
	vio_gtest_dbg("Test case vpm_api_test : api_test_hb_vio_run_raw_seq.\n");

	hb_vio_buffer_t feedback_src;
	uint32_t pipe_id = 0;

	ASSERT_EQ(hb_vio_run_raw(pipe_id, &feedback_src, 1000), -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_run_raw(pipe_id, &feedback_src, 1000), -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_run_raw(pipe_id, &feedback_src, 1000), -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_vio_run_raw(pipe_id, &feedback_src, 1000), -HB_VIO_PIPELINE_NULL_POINTER);
}

#if 0
api_test_hb_cam_set_event_callback(VpmApiTest, vpm_api_test_hb_cam_set_event_callback)
{
	vio_gtest_dbg("Test case vpm_api_test : api_test_hb_cam_set_event_callback.\n");

	uint32_t pipe_id = 0;
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_cam_init(0,cam_cfg_file), 0);
	ASSERT_EQ(hb_cam_set_event_callback(pipe_id, event_callback), HB_VIO_NO_ERR);

	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_cam_deinit(0), 0);
}
#endif
