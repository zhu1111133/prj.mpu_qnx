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
#include "hb_mem_mgr.h"
//#include "cam_common.h"

using namespace std;

namespace vps
{
namespace vpm
{
namespace
{
class test_hb_vio_run_gdc_adv : public ::testing::Test {
    protected:
	test_hb_vio_run_gdc_adv()
	{
		// You can do set-up work for each test here.
	}
	~test_hb_vio_run_gdc_adv()
	{
		// You can do clean-up work that doesn't throw exceptions here.
		(void)hb_mem_module_close();
	}

	gdc_config_t gdc_user_cfg_affine_720 = {
		0x0, // config_addr
		3110400, // config_size
		1280, // input_width
		720, // input_height
		1280, // input_stride
		1280, // output_width
		720, // output_height
		1280, // output_stride
		0, // div_width
		0, // div_height
		2, // total_planes
		0, // sequential_mode
	};
	gdc_config_t gdc_user_cfg_affine_720_90 = {
		0x0, // config_addr
		3110400, // config_size
		1280, // input_width
		720, // input_height
		1280, // input_stride
		720, // output_width
		1280, // output_height
		720, // output_stride
		0, // div_width
		0, // div_height
		2, // total_planes
		0, // sequential_mode
	};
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
	gdc_config_t gdc_user_cfg_affine_1080_90 = {
		0x0, // config_addr
		3110400, // config_size
		1920, // input_width
		1080, // input_height
		1920, // input_stride
		1080, // output_width
		1920, // output_height
		1088, // output_stride
		0, // div_width
		0, // div_height
		2, // total_planes
		0, // sequential_mode
	};
	gdc_config_t gdc_user_cfg_affine_2160 = {
		0x7, // config_addr
		3110400, // config_size
		3840, // input_width
		2160, // input_height
		3840, // input_stride
		3840, // output_width
		2160, // output_height
		3840, // output_stride
		0, // div_width
		0, // div_height
		2, // total_planes
		0, // sequential_mode
	};
	gdc_config_t gdc_user_cfg_affine_2160_90 = {
		0x7, // config_addr
		3110400, // config_size
		3840, // input_width
		2160, // input_height
		3840, // input_stride
		2160, // output_width
		3840, // output_height
		2160, // output_stride
		0, // div_width
		0, // div_height
		2, // total_planes
		0, // sequential_mode
	};
	gdc_config_t gdc_user_cfg_custom_720 = {
		0x0, // config_addr
		3110400, // config_size
		1280, // input_width
		720, // input_height
		1280, // input_stride
		1280, // output_width
		720, // output_height
		1280, // output_stride
		0, // div_width
		0, // div_height
		2, // total_planes
		0, // sequential_mode
	};
	gdc_config_t gdc_user_cfg_custom_720_90 = {
		0x0, // config_addr
		3110400, // config_size
		1280, // input_width
		720, // input_height
		1280, // input_stride
		720, // output_width
		1280, // output_height
		720, // output_stride
		0, // div_width
		0, // div_height
		2, // total_planes
		0, // sequential_mode
	};
	gdc_config_t gdc_user_cfg_custom_1080 = {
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
	gdc_config_t gdc_user_cfg_custom_1080_90 = {
		0x0, // config_addr
		3110400, // config_size
		3840, // input_width
		2160, // input_height
		3840, // input_stride
		2160, // output_width
		3840, // output_height
		2160, // output_stride
		0, // div_width
		0, // div_height
		2, // total_planes
		0, // sequential_mode
	};
	gdc_config_t gdc_user_cfg_custom_2160 = {
		0x7, // config_addr
		3110400, // config_size
		3840, // input_width
		2160, // input_height
		3840, // input_stride
		3840, // output_width
		2160, // output_height
		3840, // output_stride
		0, // div_width
		0, // div_height
		2, // total_planes
		0, // sequential_mode
	};
	gdc_config_t gdc_user_cfg_custom_2160_90 = {
		0x7, // config_addr
		3110400, // config_size
		3840, // input_width
		2160, // input_height
		3840, // input_stride
		2160, // output_width
		3840, // output_height
		2160, // output_stride
		0, // div_width
		0, // div_height
		2, // total_planes
		0, // sequential_mode
	};

	gdc_config_t gdc_user_cfg_test = {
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

	uint32_t ori_input_width = 3840;
	uint32_t ori_input_height = 2160;
	uint32_t ori_input_stride = 3840;
	uint32_t ori_output_width = 3840;
	uint32_t ori_output_height = 2160;
	uint32_t ori_output_stride = 3840;
	uint8_t ori_div_width = 0;
	uint8_t ori_div_height = 0;
	uint8_t ori_sequential_mode = 0;
	uint32_t ori_total_planes = 2;
	uint32_t ori_config_size = 3840 * 2160 * 3 / 2; // just for test

	void api_test_gdc_adv_run(const char *vio_cfg, const char *gdc_layout, gdc_config_t *gdc_cfg, uint32_t gdc_id,
				  int rotate)
	{
		gdc_config_t gdc_user_cfg;
		hb_vio_buffer_t src_buf;
		hb_vio_buffer_t dst_buf;
		uint32_t *cfg_buf = NULL;
		uint64_t config_size = 0;
		void *gdc_cfg_vaddr = NULL;

		hb_mem_common_buf_t hb_common_buf;
		int64_t alloc_flags = 0;

		memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));

		alloc_flags = HB_MEM_USAGE_PRIV_HEAP_DMA | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
			      HB_MEM_USAGE_CACHED;

		uint32_t pipe_id = 0;

		char src_input_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
		const char *src_pic = src_input_file;

		ASSERT_EQ(hb_vio_init(vio_cfg), 0);
		ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

		ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf), 0);
		int size = src_buf.img_addr.stride_size * src_buf.img_addr.height;

		printf("gdc src buffer size = %d,src_buf.img_addr.addr[0] =%p,src_buf.img_addr.addr[1]=%p\n", size,
		       src_buf.img_addr.addr[0], src_buf.img_addr.addr[1]);

		read_yuv420_file(src_pic, src_buf.img_addr.addr[0], src_buf.img_addr.addr[1], size);

		hb_mem_flush_buf_with_vaddr((uint64_t)src_buf.img_addr.addr[0], src_buf.img_info.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_buf.img_addr.addr[1], src_buf.img_info.size[1]);

		gdc_cfg_bin_gen_adv(gdc_layout, NULL, (void **)&cfg_buf, &config_size);

		gdc_cfg->config_size = config_size;
		ASSERT_EQ(hb_mem_alloc_com_buf(config_size, alloc_flags, &hb_common_buf), 0);

		gdc_cfg_vaddr = hb_common_buf.virt_addr;
		gdc_cfg->config_addr = (uint64_t)hb_common_buf.virt_addr;

		printf("pipe(%d)Test gdc cfg fd %d vaddr 0x%lx paddr 0x%lx  size %u.\n", pipe_id, hb_common_buf.fd,
		       (uintptr_t)gdc_cfg_vaddr, gdc_cfg->config_addr, gdc_cfg->config_size);

		ASSERT_NE(gdc_cfg_vaddr, (void *)NULL);
		memcpy(gdc_cfg_vaddr, cfg_buf, config_size);

		ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)hb_common_buf.virt_addr, config_size), 0);

		for (int j = 0; j < get_loops; j++) {
			ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, gdc_cfg, &src_buf, &dst_buf, rotate), 0);
			ASSERT_EQ(hb_vio_free_gdcbuf(pipe_id, &dst_buf), 0);
		}

		ASSERT_EQ(hb_vio_free_gdcbuf(pipe_id, &src_buf), 0);
		hb_vio_free_gdc_cfg(cfg_buf);
		hb_mem_free_buf_with_vaddr((uint64_t)gdc_cfg_vaddr);
		ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
		ASSERT_EQ(hb_vio_deinit(), 0);
	}
};

TEST_F(test_hb_vio_run_gdc_adv, run_gdc_free_gdc_loop)
{
	api_test_gdc_adv_run(vio_cfg_pipes_1_ddr_gdc_1080p, gdc_cfg_file_0, &gdc_user_cfg_affine_1080, gdc_id, 0);
}

TEST_F(test_hb_vio_run_gdc_adv, run_gdc_adv_affine_1080_0)
{
	api_test_gdc_adv_run(vio_cfg_pipes_1_ddr_gdc_1080p, gdc_cfg_file_0, &gdc_user_cfg_affine_1080, gdc_id, 0);
}

TEST_F(test_hb_vio_run_gdc_adv, run_gdc_adv_affine_1080_90)
{
	api_test_gdc_adv_run(vio_cfg_pipes_1_ddr_gdc_1080p_90, gdc_cfg_file_90, &gdc_user_cfg_affine_1080_90, gdc_id,
			     90);
}

TEST_F(test_hb_vio_run_gdc_adv, run_gdc_adv_affine_1080_180)
{
	api_test_gdc_adv_run(vio_cfg_pipes_1_ddr_gdc_1080p, gdc_cfg_file_0, &gdc_user_cfg_affine_1080, gdc_id, 180);
}

TEST_F(test_hb_vio_run_gdc_adv, run_gdc_adv_affine_1080_270)
{
	api_test_gdc_adv_run(vio_cfg_pipes_1_ddr_gdc_1080p_90, gdc_cfg_file_90, &gdc_user_cfg_affine_1080_90, gdc_id,
			     270);
}

TEST_F(test_hb_vio_run_gdc_adv, run_gdc_unexit_pipeid)
{
	test_api_bad_case("test_hb_vio_run_gdc_adv, run_gdc_unexit_pipeid");
	int rotate = 0;
	uint32_t pipe_mask = 2;
	int ret = testSetUP(VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p_pipe1, pipe_mask, cam_cfg_file, cam_index,
			    pipe_mask, FEEDBACK);
	if (ret != 0) {
		testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			ASSERT_EQ(hb_vio_get_data(i, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf), 0);
			hb_vio_buffer_t gdc_buf;
			EXPECT_EQ(hb_vio_run_gdc_adv(2, gdc_id, &gdc_user_cfg_affine_1080, &src_buf, &gdc_buf, rotate),
				  -HB_VIO_PIPELINE_NULL_POINTER);
			hb_vio_free_gdcbuf(i, &src_buf);
		}
	}
	testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc_adv, run_gdc_out_max_pipeid)
{
	test_api_bad_case("test_hb_vio_run_gdc_adv, run_gdc_out_max_pipeid");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testSetUP(VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p, pipe_mask, cam_cfg_file, cam_index, pipe_mask,
			    FEEDBACK);
	if (ret != 0) {
		testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			ASSERT_EQ(hb_vio_get_data(i, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf), 0);
			hb_vio_buffer_t gdc_buf;
			EXPECT_EQ(hb_vio_run_gdc_adv(HB_VIO_PIPELINE_MAX, gdc_id, &gdc_user_cfg_affine_1080, &src_buf,
						     &gdc_buf, rotate),
				  -HB_VIO_PIPELINE_ID_INVALID);
			hb_vio_free_gdcbuf(i, &src_buf);
		}
	}
	testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc_adv, run_gdc_not_start)
{
	test_api_bad_case("test_hb_vio_run_gdc_adv, run_gdc_not_start");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testSetUP(VIO_INIT, vio_cfg_pipes_1_ddr_gdc_1080p, pipe_mask, cam_cfg_file, cam_index, pipe_mask,
			    FEEDBACK);
	if (ret != 0) {
		testTearDown(VIO_INIT, pipe_mask, cam_index, pipe_mask, FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			EXPECT_EQ(hb_vio_run_gdc_adv(i, gdc_id, &gdc_user_cfg_affine_1080, &src_buf, &gdc_buf, rotate),
				  -HB_VIO_INVALID_OPERATION);
		}
	}
	testTearDown(VIO_INIT, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc_adv, run_gdc_no_gdc_cfg)
{
	test_api_bad_case("test_hb_vio_run_gdc_adv, run_gdc_no_gdc_cfg");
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
			EXPECT_EQ(hb_vio_run_gdc_adv(i, gdc_id, &gdc_user_cfg_affine_1080, &src_buf, &gdc_buf, rotate),
				  -HB_VIO_GDC_NULL_POINTER);
		}
	}
	testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc_adv, run_gdc_src_buf_null)
{
	test_api_bad_case("test_hb_vio_run_gdc_adv, run_gdc_src_buf_null");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testSetUP(VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p, pipe_mask, cam_cfg_file, cam_index, pipe_mask,
			    FEEDBACK);
	if (ret != 0) {
		testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			EXPECT_EQ(hb_vio_run_gdc_adv(i, gdc_id, &gdc_user_cfg_affine_1080, NULL, &gdc_buf, rotate),
				  -HB_VIO_GDC_RUN_SRC_BUF_NULL);
		}
	}
	testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc_adv, run_gdc_dst_buf_null)
{
	test_api_bad_case("test_hb_vio_run_gdc_adv, run_gdc_dst_buf_null");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testSetUP(VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p, pipe_mask, cam_cfg_file, cam_index, pipe_mask,
			    FEEDBACK);
	if (ret != 0) {
		testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			EXPECT_EQ(hb_vio_run_gdc_adv(i, gdc_id, &gdc_user_cfg_affine_1080, &src_buf, NULL, rotate),
				  -HB_VIO_GDC_RUN_DST_BUF_NULL);
		}
	}
	testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc_adv, run_gdc_rotate_less_zero)
{
	test_api_bad_case("test_hb_vio_run_gdc_adv, run_gdc_rotate_less_zero");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testSetUP(VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p, pipe_mask, cam_cfg_file, cam_index, pipe_mask,
			    FEEDBACK);
	if (ret != 0) {
		testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			EXPECT_EQ(hb_vio_run_gdc_adv(i, gdc_id, &gdc_user_cfg_affine_1080, &src_buf, &gdc_buf, -1),
				  -HB_VIO_GDC_RUN_INVALID_DEGREE);
		}
	}
	testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc_adv, run_gdc_rotate_45)
{
	test_api_bad_case("test_hb_vio_run_gdc_adv, run_gdc_rotate_45");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testSetUP(VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p, pipe_mask, cam_cfg_file, cam_index, pipe_mask,
			    FEEDBACK);
	if (ret != 0) {
		testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			EXPECT_EQ(hb_vio_run_gdc_adv(i, gdc_id, &gdc_user_cfg_affine_1080, &src_buf, &gdc_buf, 45),
				  -HB_VIO_GDC_RUN_INVALID_DEGREE);
		}
	}
	testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc_adv, run_gdc_user_cfg_null)
{
	test_api_bad_case("test_hb_vio_run_gdc_adv, run_gdc_user_cfg_null");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testSetUP(VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p, pipe_mask, cam_cfg_file, cam_index, pipe_mask,
			    FEEDBACK);
	if (ret != 0) {
		testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			memset(&src_buf, 0, sizeof(hb_vio_buffer_t));
			src_buf.img_addr.paddr[0] = 9;
			EXPECT_EQ(hb_vio_run_gdc_adv(i, gdc_id, NULL, &src_buf, &gdc_buf, 0),
				  -HB_VIO_GDC_RUN_ADV_CFG_NULL);
		}
	}
	testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc_adv, run_gdc_before_vio_init)
{
	test_api_bad_case("test_hb_vio_run_gdc_adv, run_gdc_before_vio_init");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testSetUP(BEFORE_VIO_INIT, vio_cfg_pipes_1_ddr_gdc_1080p, pipe_mask, cam_cfg_file, cam_index,
			    pipe_mask, FEEDBACK);
	if (ret != 0) {
		testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf = {0};
			hb_vio_buffer_t gdc_buf;
			EXPECT_EQ(hb_vio_run_gdc_adv(i, gdc_id, &gdc_user_cfg_affine_1080, &src_buf, &gdc_buf, rotate),
				  -HB_VIO_PIPELINE_NULL_POINTER);
		}
	}
	testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc_adv, run_gdc_after_vio_deinit)
{
	test_api_bad_case("test_hb_vio_run_gdc_adv, run gdc after vio deinit");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testSetUP(VIO_DEINIT, vio_cfg_pipes_1_ddr_gdc_1080p, pipe_mask, cam_cfg_file, cam_index, pipe_mask,
			    FEEDBACK);
	if (ret != 0) {
		testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			EXPECT_EQ(hb_vio_run_gdc_adv(i, gdc_id, &gdc_user_cfg_affine_1080, &src_buf, &gdc_buf, rotate),
				  -HB_VIO_PIPELINE_NULL_POINTER);
		}
	}
	testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc_adv, run_gdc_before_start)
{
	test_api_bad_case("test_hb_vio_run_gdc_adv, run_gdc_before_start");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testSetUP(VIO_INIT, vio_cfg_pipes_1_ddr_gdc_1080p, pipe_mask, cam_cfg_file, cam_index, pipe_mask,
			    FEEDBACK);
	if (ret != 0) {
		testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			memset(&src_buf, 0, sizeof(hb_vio_buffer_t));
			src_buf.img_addr.paddr[0] = 9;

			EXPECT_EQ(hb_vio_run_gdc_adv(i, gdc_id, &gdc_user_cfg_affine_1080, &src_buf, &gdc_buf, rotate),
				  -HB_VIO_INVALID_OPERATION);
		}
	}
	testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(test_hb_vio_run_gdc_adv, run_gdc_after_stop)
{
	test_api_bad_case("test_hb_vio_run_gdc_adv, run_gdc_after_stop");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int ret = testSetUP(VIO_STOP, vio_cfg_pipes_1_ddr_gdc_1080p, pipe_mask, cam_cfg_file, cam_index, pipe_mask,
			    FEEDBACK);
	if (ret != 0) {
		testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			memset(&src_buf, 0, sizeof(hb_vio_buffer_t));
			src_buf.img_addr.paddr[0] = 9;

			EXPECT_EQ(hb_vio_run_gdc_adv(i, gdc_id, &gdc_user_cfg_affine_1080, &src_buf, &gdc_buf, rotate),
				  -HB_VIO_INVALID_OPERATION);
		}
	}
	testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

#ifdef J6E_PROJECT

TEST_F(test_hb_vio_run_gdc_adv, run_gdc_id_one)
{
	test_api_bad_case("test_hb_vio_run_gdc_adv, run_gdc_id_one");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int gdc_hw_id = 1;
	int ret = testSetUP(VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p, pipe_mask, cam_cfg_file, cam_index, pipe_mask,
			    FEEDBACK);
	if (ret != 0) {
		testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			memset(&src_buf, 0, sizeof(hb_vio_buffer_t));
			src_buf.img_addr.paddr[0] = 9;
			EXPECT_EQ(hb_vio_run_gdc_adv(i, gdc_hw_id, &gdc_user_cfg_affine_1080, &src_buf, &gdc_buf,
						     rotate),
				  -HB_VIO_GDC_INVALID_HW_ID);
		}
	}
	testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

#else

TEST_F(test_hb_vio_run_gdc_opt, run_gdc_id_two)
{
	test_api_bad_case("test_hb_vio_run_gdc_opt, run_gdc_id_two");
	int rotate = 0;
	uint32_t pipe_mask = 1;
	int gdc_hw_id = 2;
	int ret = testSetUP(VIO_START, vio_cfg_pipes_1_ddr_gdc_1080p, pipe_mask, cam_cfg_file, cam_index, pipe_mask,
			    FEEDBACK);
	if (ret != 0) {
		testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			hb_vio_buffer_t gdc_buf;
			EXPECT_EQ(hb_vio_run_gdc_adv(i, gdc_hw_id, &gdc_user_cfg_affine_1080, &src_buf, &gdc_buf,
						     rotate),
				  -HB_VIO_GDC_INVALID_HW_ID);
		}
	}
	testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

#endif

#if 0
            TEST_F(test_hb_vio_run_gdc_adv, run_gdc_adv_input_width_gt_4096){
                test_api_bad_case("hb_vio_run_gdc_adv, run gdc adv gdc_cfg.input_width=4096 ");
                gdc_user_cfg_test.input_width = 4096;
                api_test_run_gdc_adv_badcase(-HB_VIO_GDC_INVALID_CONFIG, &gdc_user_cfg_test, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
                gdc_user_cfg_test.input_width = ori_input_width;
            }

            TEST_F(test_hb_vio_run_gdc_adv, run_gdc_adv_input_height_gt_4096){
                test_api_bad_case("hb_vio_run_gdc_adv, run gdc adv gdc_cfg.input_height=4096 ");
                gdc_user_cfg_test.input_height = 4096;
                api_test_run_gdc_adv_badcase(-HB_VIO_GDC_INVALID_CONFIG, &gdc_user_cfg_test, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
                gdc_user_cfg_test.input_height = ori_input_height;
            }

            TEST_F(test_hb_vio_run_gdc_adv, run_gdc_adv_input_stride_gt_4096){
                test_api_bad_case("hb_vio_run_gdc_adv, run gdc adv gdc_cfg.input_stride=4096 ");
                gdc_user_cfg_test.input_stride = 4096;
                api_test_run_gdc_adv_badcase(-HB_VIO_GDC_INVALID_CONFIG, &gdc_user_cfg_test, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
                gdc_user_cfg_test.input_height = ori_input_stride;
            }

            TEST_F(test_hb_vio_run_gdc_adv, run_gdc_adv_output_width_gt_4096){
                test_api_bad_case("hb_vio_run_gdc_adv, run gdc adv gdc_cfg.output_width=4096 ");
                gdc_user_cfg_test.output_width = 4096;
                api_test_run_gdc_adv_badcase(-HB_VIO_GDC_INVALID_CONFIG, &gdc_user_cfg_test, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
                gdc_user_cfg_test.output_width = ori_output_width;
            }

            TEST_F(test_hb_vio_run_gdc_adv, run_gdc_adv_output_height_gt_4096){
                test_api_bad_case("hb_vio_run_gdc_adv, run gdc adv gdc_cfg.output_height=4096 ");
                gdc_user_cfg_test.output_height = 4096;
                api_test_run_gdc_adv_badcase(-HB_VIO_GDC_INVALID_CONFIG, &gdc_user_cfg_test, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
                gdc_user_cfg_test.output_height = ori_output_height;
            }

            TEST_F(test_hb_vio_run_gdc_adv, run_gdc_adv_output_stride_gt_4096){
                test_api_bad_case("hb_vio_run_gdc_adv, run gdc adv gdc_cfg.output_stride=4096 ");
                gdc_user_cfg_test.output_stride = 4096;
                api_test_run_gdc_adv_badcase(-HB_VIO_GDC_INVALID_CONFIG, &gdc_user_cfg_test, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
                gdc_user_cfg_test.output_height = ori_output_stride;
            }

            TEST_F(test_hb_vio_run_gdc_adv, run_gdc_adv_input_width_lt_0){
                test_api_bad_case("hb_vio_run_gdc_adv, run gdc adv gdc_cfg.input_width=0 ");
                gdc_user_cfg_test.input_width = 0;
                api_test_run_gdc_adv_badcase(-HB_VIO_GDC_INVALID_CONFIG, &gdc_user_cfg_test, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
                gdc_user_cfg_test.input_width = ori_input_width;
            }

            TEST_F(test_hb_vio_run_gdc_adv, run_gdc_adv_input_height_lt_0){
                test_api_bad_case("hb_vio_run_gdc_adv, run gdc adv gdc_cfg.input_height=0 ");
                gdc_user_cfg_test.input_height = 0;
                api_test_run_gdc_adv_badcase(-HB_VIO_GDC_INVALID_CONFIG, &gdc_user_cfg_test, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
                gdc_user_cfg_test.input_height = ori_input_height;
            }

            TEST_F(test_hb_vio_run_gdc_adv, run_gdc_adv_input_stride_lt_0){
                test_api_bad_case("hb_vio_run_gdc_adv, run gdc adv gdc_cfg.input_stride=0 ");
                gdc_user_cfg_test.input_stride = 0;
                api_test_run_gdc_adv_badcase(-HB_VIO_GDC_INVALID_CONFIG, &gdc_user_cfg_test, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
                gdc_user_cfg_test.input_height = ori_input_stride;
            }

            TEST_F(test_hb_vio_run_gdc_adv, run_gdc_adv_output_width_lt_0){
                test_api_bad_case("hb_vio_run_gdc_adv, run gdc adv gdc_cfg.output_width=0 ");
                gdc_user_cfg_test.output_width = 0;
                api_test_run_gdc_adv_badcase(-HB_VIO_GDC_INVALID_CONFIG, &gdc_user_cfg_test, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
                gdc_user_cfg_test.output_width = ori_output_width;
            }

            TEST_F(test_hb_vio_run_gdc_adv, run_gdc_adv_output_height_lt_0){
                test_api_bad_case("hb_vio_run_gdc_adv, run gdc adv gdc_cfg.output_height=0 ");
                gdc_user_cfg_test.output_height = 0;
                api_test_run_gdc_adv_badcase(-HB_VIO_GDC_INVALID_CONFIG, &gdc_user_cfg_test, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
                gdc_user_cfg_test.output_height = ori_output_height;
            }

            TEST_F(test_hb_vio_run_gdc_adv, run_gdc_adv_output_stride_lt_0){
                test_api_bad_case("hb_vio_run_gdc_adv, run gdc adv gdc_cfg.output_stride=0 ");
                gdc_user_cfg_test.output_stride = 0;
                api_test_run_gdc_adv_badcase(-HB_VIO_GDC_INVALID_CONFIG, &gdc_user_cfg_test, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
                gdc_user_cfg_test.output_height = ori_output_stride;
            }

            TEST_F(test_hb_vio_run_gdc_adv, run_gdc_adv_output_width_gt_input_width){
                test_api_bad_case("hb_vio_run_gdc_adv, run gdc adv gdc_cfg.output_width > gdc_cfg.input_width");
                gdc_user_cfg_test.input_stride = 1920;
                gdc_user_cfg_test.output_stride = 2160;
                api_test_run_gdc_adv_badcase(-HB_VIO_GDC_INVALID_CONFIG, &gdc_user_cfg_test, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
                gdc_user_cfg_test.input_stride = ori_input_stride;
                gdc_user_cfg_test.output_stride = ori_output_stride;
            }

            TEST_F(test_hb_vio_run_gdc_adv, run_gdc_adv_output_height_gt_input_height){
                test_api_bad_case("hb_vio_run_gdc_adv, run gdc adv gdc_cfg.output_height > gdc_cfg.input_height");
                gdc_user_cfg_test.input_height = 1920;
                gdc_user_cfg_test.output_height = 2160;
                api_test_run_gdc_adv_badcase(-HB_VIO_GDC_INVALID_CONFIG, &gdc_user_cfg_test, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
                gdc_user_cfg_test.input_height = ori_input_height;
                gdc_user_cfg_test.output_height = ori_output_height;
            }

            TEST_F(test_hb_vio_run_gdc_adv, run_gdc_adv_output_stride_gt_input_stride){
                test_api_bad_case("hb_vio_run_gdc_adv, run gdc adv gdc_cfg.output_height > gdc_cfg.input_height");
                gdc_user_cfg_test.input_stride = 1920;
                gdc_user_cfg_test.output_stride = 2160;
                api_test_run_gdc_adv_badcase(-HB_VIO_GDC_INVALID_CONFIG, &gdc_user_cfg_test, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
                gdc_user_cfg_test.input_stride = ori_input_stride;
                gdc_user_cfg_test.output_stride = ori_output_stride;
            }

            // TEST_F(test_hb_vio_run_gdc_adv, run_gdc_adv_config_size_0){
            //      test_api_bad_case("hb_vio_run_gdc_adv, run gdc adv gdc_cfg.config_size=0 ");
            //      gdc_user_cfg_test.config_size = 0;
            //      api_test_run_gdc_adv_badcase(-HB_VIO_GDC_INVALID_CONFIG, &gdc_user_cfg_test, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
            //      gdc_user_cfg_test.config_size = ori_config_size;
            // }

            TEST_F(test_hb_vio_run_gdc_adv, run_gdc_adv_total_planes_0){
                test_api_bad_case("hb_vio_run_gdc_adv, run gdc adv gdc_cfg.total_planes=0 ");
                gdc_user_cfg_test.total_planes = 0;
                api_test_run_gdc_adv_badcase(-HB_VIO_GDC_INVALID_CONFIG, &gdc_user_cfg_test, gdc_id, 0, HB_VIO_GDC_FEEDBACK_SRC_DATA, VIO_START, vio_cfg_file, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, sensor_type);
                gdc_user_cfg_test.total_planes = ori_total_planes;
            }

#endif

}
}
}
