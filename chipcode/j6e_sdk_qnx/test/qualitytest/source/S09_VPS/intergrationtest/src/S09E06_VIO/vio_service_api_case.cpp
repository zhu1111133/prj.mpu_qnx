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

#define vio_test_pr_fmt(fmt) "[VIO TEST VIO SERVICE API TC]:[%s][%d]" fmt, __func__, __LINE__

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
#define api_test_hb_vio_get_data_seq(x, y) TEST_F(x, y)
#define api_test_hb_vio_get_data_conditional_seq(x, y) TEST_F(x, y)
#define api_test_hb_vio_free_pymbuf_seq(x, y) TEST_F(x, y)
#define api_test_hb_vio_free_gdcbuf_seq(x, y) TEST_F(x, y)
#define api_test_hb_vio_run_pym_seq(x, y) TEST_F(x, y)
#define api_test_hb_vio_run_gdc_adv_seq(x, y) TEST_F(x, y)

using namespace ::testing;

class VioServiceApiTest : public testing::Test {
    protected:
	virtual void SetUp()
	{
		std::cout << "SetUp VioServiceApiTest case" << std::endl;
		m_pipeid = 0;
	}

	virtual void TearDown()
	{
		std::cout << "TearDown VioServiceApiTest case" << std::endl;
	}

    public:
	uint32_t m_pipeid;
};

//static void vpm_data_cb_receive(uint32_t pipe_id, uint32_t info, void *data, void *userdata)
//{
//vio_gtest_dbg("pipe_id(%u), callback type(%u) data receiverd.\n", pipe_id, info);
//return;
//}

api_test_hb_vio_init(VioServiceApiTest, vio_service_api_test_hb_vio_init)
{
	vio_gtest_info("Test case vpm_api_test :api_test_hb_vio_init\n");
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_vio_init(NULL), -HB_VIO_CLIENT_PARAM_NULL);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_start_pipeline(VioServiceApiTest, vio_service_api_test_hb_vio_start_pipeline)
{
	uint32_t pipe_id = 0;
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_start_pipeline.\n");
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_vio_start_pipeline(pipe_id + 1), -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_start_pipeline(-1), -HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_vio_start_pipeline(HB_VIO_PIPELINE_MAX), -HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_stop_pipeline(VioServiceApiTest, vio_service_api_test_hb_vio_stop_pipeline)
{
	uint32_t pipe_id = 0;
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_start_pipeline.\n");
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	//	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id + 1), -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_stop_pipeline(-1), -HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_vio_stop_pipeline(HB_VIO_PIPELINE_MAX), -HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_get_param(VioServiceApiTest, vio_service_api_test_hb_vio_get_param)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_get_param.\n");
	uint32_t pipe_id = 0;
	chn_img_info_t img_info;
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_get_param(pipe_id, HB_VIO_CALLBACK_ENABLE, &img_info), -HB_VIO_NOT_SUPPORT_FUNC);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_get_data(VioServiceApiTest, vio_service_api_test_hb_vio_get_data)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_get_data.\n");
	uint32_t pipe_id = 0;
	pym_buffer_v3_t pym_buf;
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	//	ASSERT_EQ(hb_vio_get_data(pipe_id + 1, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_get_data(-1, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_vio_get_data(HB_VIO_PIPELINE_MAX, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_DATA_TYPE_INVALID, &pym_buf), -HB_VIO_CLIENT_BAD_TYPE);
	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_DATA_TYPE_MAX, &pym_buf), -HB_VIO_CLIENT_BAD_TYPE);
	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_PYM_DATA_V3, NULL), -HB_VIO_CLIENT_PARAM_NULL);
	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_GDC_DATA, NULL), -HB_VIO_CLIENT_PARAM_NULL);
	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, NULL), -HB_VIO_CLIENT_PARAM_NULL);
	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_GDC_FEEDBACK_SRC_DATA, NULL), -HB_VIO_CLIENT_PARAM_NULL);
	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_SIF_FEEDBACK_SRC_DATA, NULL), -HB_VIO_CLIENT_PARAM_NULL);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_get_data_conditional(VioServiceApiTest, vio_service_api_test_hb_vio_get_data_conditional)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_get_data_conditional.\n");
	uint32_t pipe_id = 0;
	pym_buffer_v3_t pym_buf;
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_vio_get_data_conditional(pipe_id + 1, HB_VIO_PYM_DATA_V3, &pym_buf, 0),
	//  -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_get_data_conditional(-1, HB_VIO_PYM_DATA_V3, &pym_buf, 0), -HB_VIO_NOT_SUPPORT_FUNC);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_free_ispbuf(VioServiceApiTest, vio_service_api_test_hb_vio_free_ispbuf)
{
	vio_gtest_info("Test case vpm_api_test : hb_vio_free_ispbuf.\n");
	uint32_t pipe_id = 0;
	hb_vio_buffer_t isp_buf;
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_free_ispbuf(pipe_id, &isp_buf), -HB_VIO_NOT_SUPPORT_FUNC);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_free_pymbuf(VioServiceApiTest, vio_service_api_test_hb_vio_free_pymbuf)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_free_pymbuf.\n");
	uint32_t pipe_id = 0;
	pym_buffer_v3_t pym_buf;
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_vio_free_pymbuf(pipe_id + 1, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_free_pymbuf(-1, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_vio_free_pymbuf(HB_VIO_PIPELINE_MAX, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_vio_free_pymbuf(pipe_id, HB_VIO_PYM_DATA_V3, NULL), -HB_VIO_CLIENT_PARAM_NULL);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_free_gdcbuf(VioServiceApiTest, vio_service_api_test_hb_vio_free_gdcbuf)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_free_gdcbuf.\n");
	uint32_t pipe_id = 0;
	hb_vio_buffer_t gdc_buf;
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	gdc_buf.img_info.data_type = HB_VIO_GDC_DATA;
	//ASSERT_EQ(hb_vio_free_gdcbuf(pipe_id + 1, &gdc_buf), -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_free_gdcbuf(-1, &gdc_buf), -HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_vio_free_gdcbuf(HB_VIO_PIPELINE_MAX, &gdc_buf), -HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_vio_free_gdcbuf(pipe_id, NULL), -HB_VIO_CLIENT_PARAM_NULL);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_run_pym(VioServiceApiTest, vio_service_api_test_hb_vio_run_pym)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_run_pym.\n");

	uint32_t pipe_id = 0;
	hb_vio_buffer_t pym_src_buf;
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_vio_run_pym(pipe_id + 1, &pym_src_buf), -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_run_pym(-1, &pym_src_buf), -HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_vio_run_pym(HB_VIO_PIPELINE_MAX, &pym_src_buf), -HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_vio_run_pym(pipe_id, NULL), -HB_VIO_CLIENT_PARAM_NULL);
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

api_test_hb_vio_run_gdc(VioServiceApiTest, vio_service_api_test_hb_vio_run_gdc)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_run_gdc.\n");
	uint32_t pipe_id = 0;
	hb_vio_buffer_t gdc_src_buf;
	hb_vio_buffer_t gdc_dst_buf;
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_run_gdc(pipe_id, &gdc_src_buf, &gdc_dst_buf, 0), -HB_VIO_NOT_SUPPORT_FUNC);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_run_gdc_opt(VioServiceApiTest, vio_service_api_test_hb_vio_run_gdc_opt)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_run_gdc_opt.\n");

	uint32_t pipe_id = 0;
	hb_vio_buffer_t gdc_src_buf;
	hb_vio_buffer_t gdc_dst_buf;
	uint32_t gdc_id = 0;

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, gdc_id, &gdc_src_buf, &gdc_dst_buf, 0), -HB_VIO_NOT_SUPPORT_FUNC);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_run_gdc_adv(VioServiceApiTest, vio_service_api_test_hb_vio_run_gdc_adv)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_run_gdc_adv.\n");

	uint32_t pipe_id = 0;
	hb_vio_buffer_t gdc_src_buf = {0};
	hb_vio_buffer_t gdc_dst_buf = {0};
	uint32_t gdc_id = 0;
	gdc_config_t gdc_cfg;

	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 7760;
	void *gdc_cfg_vaddr = NULL;
	hb_mem_common_buf_t hb_common_buf;
	int64_t alloc_flags = 0;
	alloc_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
		      HB_MEM_USAGE_CACHED;

	vpm_hb_mem_init();

	gdc_cfg.input_width = 1920;
	gdc_cfg.input_height = 1080;
	gdc_cfg.input_stride = 1920;
	gdc_cfg.output_width = 1920;
	gdc_cfg.output_height = 1080;
	gdc_cfg.output_stride = 1920;
	gdc_cfg.div_width = 0;
	gdc_cfg.div_height = 0;
	gdc_cfg.sequential_mode = 0;
	gdc_cfg.total_planes = 2;
	gdc_cfg.config_size = config_size;

	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
	ASSERT_EQ(hb_mem_alloc_com_buf(config_size, alloc_flags, &hb_common_buf), 0);
	gdc_cfg_vaddr = hb_common_buf.virt_addr;
	gdc_cfg.config_addr = (uint64_t)hb_common_buf.virt_addr;

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	//ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id + 1, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
	//  -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_run_gdc_adv(-1, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0), -HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_vio_run_gdc_adv(HB_VIO_PIPELINE_MAX, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_CLIENT_BAD_PIPEID);

	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, NULL, &gdc_dst_buf, 0), -HB_VIO_CLIENT_PARAM_NULL);
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, NULL, 0), -HB_VIO_CLIENT_PARAM_NULL);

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

	gdc_src_buf.img_info.buf_index = 0;
	gdc_src_buf.img_info.pipeline_id = 0;
	gdc_src_buf.img_info.data_type = HB_VIO_GDC_DATA;
	gdc_src_buf.img_addr.paddr[0] = 1;

	gdc_id = -1;
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_GDC_INVALID_HW_ID);
	gdc_id = 2;
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_GDC_INVALID_HW_ID);

	gdc_id = 0;
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, NULL, &gdc_src_buf, &gdc_dst_buf, 0), -HB_VIO_CLIENT_PARAM_NULL);

	hb_mem_free_buf_with_vaddr((uint64_t)gdc_cfg_vaddr);
	vpm_hb_mem_deinit();

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_run_gdc_adv_user(VioServiceApiTest, vio_service_api_test_hb_vio_run_gdc_adv_user)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_run_gdc_adv_user.\n");

	uint32_t pipe_id = 0;
	hb_vio_buffer_t gdc_src_buf;
	hb_vio_buffer_t gdc_dst_buf;
	uint32_t gdc_id = 0;
	gdc_config_t gdc_cfg = {0};

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_NOT_SUPPORT_FUNC);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_gen_gdc_cfg(VioServiceApiTest, vio_service_api_test_hb_vio_gen_gdc_cfg)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_gen_gdc_cfg.\n");

	uint32_t pipe_id = 0;
	param_t gdc_parm;
	window_t wnds;
	uint32_t wnd_num = 0;
	void *cfg_buf = NULL;
	uint64_t cfg_size = 0;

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

api_test_hb_vio_set_gdc_cfg(VioServiceApiTest, vio_service_api_test_hb_vio_set_gdc_cfg)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_set_gdc_cfg.\n");
	uint32_t pipe_id = 0;
	uint32_t cfg_buf = 0;
	uint64_t cfg_size = 0;

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_set_gdc_cfg(pipe_id, &cfg_buf, cfg_size), -HB_VIO_NOT_SUPPORT_FUNC);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_set_gdc_cfg_opt(VioServiceApiTest, vio_service_api_test_hb_vio_set_gdc_cfg_opt)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_set_gdc_cfg_opt.\n");
	uint32_t pipe_id = 0;
	uint32_t cfg_buf = 0;
	uint64_t cfg_size = 0;
	uint32_t gdc_id = 0;

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_set_gdc_cfg_opt(pipe_id, gdc_id, &cfg_buf, cfg_size), -HB_VIO_NOT_SUPPORT_FUNC);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_vio_run_raw(VioServiceApiTest, vio_service_api_test_hb_vio_run_raw)
{
	vio_gtest_dbg("Test case vpm_api_test : api_test_hb_vio_run_raw.\n");

	hb_vio_buffer_t feedback_src;
	uint32_t pipe_id = 0;
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_run_raw(pipe_id, &feedback_src, 1000), -HB_VIO_NOT_SUPPORT_FUNC);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_vpm_init_deinit_seq_one(VioServiceApiTest, vio_service_api_test_vpm_init_deinit_seq_one)
{
	vio_gtest_dbg("Test case vpm_api_test : vpm_init_deinit.\n");
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_vio_deinit(), -HB_VIO_INVALID_OPERATION);
}

api_test_vpm_init_deinit_seq_two(VioServiceApiTest, vio_service_api_test_vpm_init_deinit_seq_two)
{
	vio_gtest_dbg("Test case vpm_api_test : vpm_init_deinit_seq.\n");
	ASSERT_EQ(hb_vio_deinit(), -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_vpm_init_deinit_loop(VioServiceApiTest, vio_service_api_test_vpm_init_deinit_loop)
{
	for (int i = 0; i < 10; i++) {
		vio_gtest_dbg("Test case vpm_api_test : "
			      "vpm_init_deinit_loop %d in total %d.\n",
			      i, 10);
		ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
		ASSERT_EQ(hb_vio_deinit(), 0);
	}
}

api_test_vpm_init_start_stop_deinit(VioServiceApiTest, vio_service_api_test_vpm_init_start_stop_deinit)
{
	uint32_t pipe_id = 0;
	vio_gtest_dbg("Test case vpm_api_test : vpm_init_start_stop_deinit.\n");
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_vpm_init_start_stop_deinit_loop(VioServiceApiTest, vio_service_api_test_vpm_init_start_stop_deinit_loop)
{
	uint32_t pipe_id = 0;
	for (int i = 0; i < 10; i++) {
		vio_gtest_dbg("--- Test case vpm_api_test : vpm_init_start_stop_deinit_loop"
			      "%d in total %d.\n",
			      i, 10);
		ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
		ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
		ASSERT_EQ(hb_vio_deinit(), 0);
	}
}

api_test_vpm_init_start_stop_deinit_check(VioServiceApiTest, vio_service_api_test_vpm_init_start_stop_deinit_check)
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

api_test_vpm_init_start_stop_deinit_seq(VioServiceApiTest, vio_service_api_test_vpm_init_start_stop_deinit_seq)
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

api_test_hb_vio_get_data_seq(VioServiceApiTest, vio_service_api_test_hb_vio_get_data_seq)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_get_data_seq.\n");

	uint32_t pipe_id = 0;

	pym_buffer_v3_t pym_buf;
	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_PIPELINE_NULL_POINTER);
	//ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	//ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	//vio_gtest_info("1432 Test case vpm_api_test : hb_vio_get_data.\n");
	//ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf), -24);
	//ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf), -24);
	//ASSERT_EQ(hb_vio_deinit(), 0);
	//ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_PIPELINE_NULL_POINTER);
}

api_test_hb_vio_get_data_conditional_seq(VioServiceApiTest, vio_service_api_test_hb_vio_get_data_conditional_seq)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_get_data_conditional_seq.\n");

	uint32_t pipe_id = 0;
	pym_buffer_v3_t pym_buf;
	ASSERT_EQ(hb_vio_get_data_conditional(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf, 0), -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_vio_get_data_conditional(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf, 0), -HB_VIO_PIPELINE_NULL_POINTER);
}

api_test_hb_vio_free_pymbuf_seq(VioServiceApiTest, vio_service_api_test_hb_vio_free_pymbuf_seq)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_free_pymbuf_seq.\n");

	uint32_t pipe_id = 0;
	pym_buffer_v3_t pym_buf = {0};
	ASSERT_EQ(hb_vio_free_pymbuf(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_PIPELINE_NULL_POINTER);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	ASSERT_EQ(hb_vio_deinit(), 0);

	ASSERT_EQ(hb_vio_free_pymbuf(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf), -HB_VIO_PIPELINE_NULL_POINTER);
}

api_test_hb_vio_free_gdcbuf_seq(VioServiceApiTest, vio_service_api_test_hb_vio_free_gdcbuf_seq)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_free_gdcbuf_seq.\n");

	uint32_t pipe_id = 0;
	hb_vio_buffer_t gdc_buf = {0};
	ASSERT_EQ(hb_vio_free_gdcbuf(pipe_id, &gdc_buf), -HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_vio_free_gdcbuf(pipe_id, &gdc_buf), -HB_VIO_PIPELINE_NULL_POINTER);
}

api_test_hb_vio_run_pym_seq(VioServiceApiTest, vio_service_api_test_hb_vio_run_pym_seq)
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

api_test_hb_vio_run_gdc_adv_seq(VioServiceApiTest, vio_service_api_test_hb_vio_run_gdc_adv_seq)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_run_gdc_adv_seq.\n");

	uint32_t pipe_id = 0;
	hb_vio_buffer_t gdc_src_buf = {0};
	hb_vio_buffer_t gdc_dst_buf = {0};
	uint32_t gdc_id = 0;
	gdc_config_t gdc_cfg;

	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 7760;
	void *gdc_cfg_vaddr = NULL;
	hb_mem_common_buf_t hb_common_buf;
	int64_t alloc_flags = 0;
	alloc_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
		      HB_MEM_USAGE_CACHED;

	vpm_hb_mem_init();

	gdc_cfg.input_width = 1920;
	gdc_cfg.input_height = 1080;
	gdc_cfg.input_stride = 1920;
	gdc_cfg.output_width = 1920;
	gdc_cfg.output_height = 1080;
	gdc_cfg.output_stride = 1920;
	gdc_cfg.div_width = 0;
	gdc_cfg.div_height = 0;
	gdc_cfg.sequential_mode = 0;
	gdc_cfg.total_planes = 2;
	gdc_cfg.config_size = config_size;

	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
	ASSERT_EQ(hb_mem_alloc_com_buf(config_size, alloc_flags, &hb_common_buf), 0);
	gdc_cfg_vaddr = hb_common_buf.virt_addr;
	gdc_cfg.config_addr = (uint64_t)hb_common_buf.virt_addr;

	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_PIPELINE_NULL_POINTER);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &gdc_src_buf, &gdc_dst_buf, 0),
		  -HB_VIO_PIPELINE_NULL_POINTER);

	hb_mem_free_buf_with_vaddr((uint64_t)gdc_cfg_vaddr);
	vpm_hb_mem_deinit();
}

#if 0
api_test_hb_isp_get_ae_info(VioServiceApiTest, api_test_hb_isp_get_ae_info)
{
	vio_gtest_dbg("Test case vpm_api_test : api_test_hb_isp_get_ae_info.\n");

	uint32_t pipe_id = 0;
    ae_info_t ae_info;
	ASSERT_EQ(hb_isp_get_ae_info(0, &ae_info),-HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_isp_get_ae_info(0, &ae_info),-HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_isp_get_ae_info(-1, &ae_info),-HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_isp_get_ae_info(HB_VIO_PIPELINE_MAX, &ae_info),-HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_isp_get_ae_info(0, NULL),-HB_VIO_CLIENT_PARAM_NULL);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_isp_get_ae_info(0, &ae_info),-HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_isp_get_ae_info(0, &ae_info),-HB_VIO_PIPELINE_NULL_POINTER);

}

api_test_hb_isp_get_awb_info(VioServiceApiTest, api_test_hb_isp_get_awb_info)
{
	vio_gtest_dbg("Test case vpm_api_test : api_test_hb_isp_get_awb_info.\n");

	uint32_t pipe_id = 0;
    awb_info_t awb_info;
	ASSERT_EQ(hb_isp_get_awb_info(0, &awb_info),-HB_VIO_PIPELINE_NULL_POINTER);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_isp_get_awb_info(0, &awb_info),-HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_isp_get_awb_info(-1, &awb_info),-HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_isp_get_awb_info(HB_VIO_PIPELINE_MAX, &awb_info),-HB_VIO_CLIENT_BAD_PIPEID);
	ASSERT_EQ(hb_isp_get_awb_info(0, NULL),-HB_VIO_CLIENT_PARAM_NULL);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_isp_get_awb_info(0, &awb_info),-HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_deinit(), 0);
	ASSERT_EQ(hb_isp_get_awb_info(0, &awb_info),-HB_VIO_PIPELINE_NULL_POINTER);

}
#endif
