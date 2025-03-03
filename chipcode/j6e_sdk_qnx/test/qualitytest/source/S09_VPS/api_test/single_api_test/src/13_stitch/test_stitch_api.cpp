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
#include "common_utils.h"
#include "vpm_pym_case.h"
#include "vpm_gdc_case.h"
#include "gdc_json_parser.h"
#include "vpm_test.h"
#include "dp_worker.h"
#include "md5.h"
#include "iar_draw.h"
#include "buf_info_convert.h"
#include "bpu_process.h"
#include "frame_info_state_check.h"
#include "hb_mem_mgr.h"
#include "hbn_vpf_interface.h"
#include "stitch_process.h"
#include "hb_videostitch_interface.h"
#include "hbn_sth_cfg.h"
#include <stdlib.h>
#include <time.h>
#include <string>
#include "hb_camera_interface.h"
#include "hb_vpfhl_interface.h"

#define vio_test_pr_fmt(fmt) "[VIO TEST STH TC]:[%s][%d]" fmt, __func__, __LINE__

using namespace ::testing;

class VpmSthApiTest : public testing::Test {
    protected:
	virtual void SetUp()
	{
		std::cout << "SetUp VpmSthApiTest case" << std::endl;
		pthread_mutex_init(&sth_lock, NULL);
		dp_worker_init();
		m_pipeid = 0;
		vpm_frame_check_init();
	}

	virtual void TearDown()
	{
		std::cout << "TearDown VpmSthApiTest case" << std::endl;
		pthread_mutex_destroy(&sth_lock);
		dp_worker_deinit();
	}

	public:
	uint32_t m_pipeid;
	pthread_mutex_t sth_lock;
};



TEST_F(VpmSthApiTest, api_test_hb_videostitch_init)
{
	vio_gtest_info("------- Test case VpmSthApiTest sth_api_test -----\n");
	vpm_test_context ctx;
	int32_t i;
	memset(&ctx, 0x0, sizeof(vpm_test_context));
	ctx.run_time = 10;
	ctx.need_dump = 0;
	ctx.need_gdc_process = -1;
	ctx.need_pym_process = 0;
	ctx.work_info.pipe_id = (uint32_t)pipe_id;
	ctx.work_info.data_type = HB_VIO_PYM_DATA_V3;
	ctx.work_info.running = 1;
	context_info_check(&ctx);

	for (i = 0; i < ctx.loop_cnt; i++) {
		ASSERT_EQ(hb_videostitch_init(), 0);
		ASSERT_EQ(hb_videostitch_deinit(), 0);
		//重复init
		ASSERT_EQ(hb_videostitch_init(), 0);
		ASSERT_EQ(hb_videostitch_init(), 0);
		ASSERT_EQ(hb_videostitch_deinit(), 0);
	}
}

TEST_F(VpmSthApiTest, api_test_hb_videostitch_deinit)
{
	vio_gtest_info("------- Test case VpmSthApiTest sth_api_test -----\n");
	vpm_test_context ctx;
	int32_t i;
	memset(&ctx, 0x0, sizeof(vpm_test_context));
	ctx.run_time = 10;
	ctx.need_dump = 0;
	ctx.need_gdc_process = -1;
	ctx.need_pym_process = 0;
	ctx.work_info.pipe_id = (uint32_t)pipe_id;
	ctx.work_info.data_type = HB_VIO_PYM_DATA_V3;
	ctx.work_info.running = 1;
	context_info_check(&ctx);

	for (i = 0; i < ctx.loop_cnt; i++) {
		//未初始化时 deinit, process
		ASSERT_EQ(hb_videostitch_deinit(), -HB_VPS_VIDEOSTITCH_INVALID_STATUS);

		// 正常init deinit
		ASSERT_EQ(hb_videostitch_init(), 0);
		ASSERT_EQ(hb_videostitch_deinit(), 0);
	}
}

TEST_F(VpmSthApiTest, api_test_hb_videostitch_calc_outbuf_size)
{
	vio_gtest_info("------- Test case VpmSthApiTest sth_api_test -----\n");
	vpm_test_context ctx;
	int32_t i;
	memset(&ctx, 0x0, sizeof(vpm_test_context));
	ctx.loop_cnt = 1;
	context_info_check(&ctx);
	buffer_offset_t buf_offset;

	for (i = 0; i < ctx.loop_cnt; i++) {
		ASSERT_EQ(hb_videostitch_calc_outbuf_size(DST_W_MAX, DST_H_MAX, &buf_offset),
			  -HB_VPS_VIDEOSTITCH_INVALID_STATUS);
		ASSERT_EQ(hb_videostitch_init(), 0);

		ASSERT_EQ(hb_videostitch_calc_outbuf_size(DST_W_MAX, DST_H_MAX, &buf_offset), 0);

		ASSERT_EQ(hb_videostitch_calc_outbuf_size(DST_W_MAX + 1, DST_H_MAX, &buf_offset),
			  -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);
		ASSERT_EQ(hb_videostitch_calc_outbuf_size(DST_W_MAX, DST_H_MAX + 1, &buf_offset),
			  -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);

		ASSERT_EQ(hb_videostitch_calc_outbuf_size((uint32_t)-1, DST_H_MAX, &buf_offset),
			  -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);
		ASSERT_EQ(hb_videostitch_calc_outbuf_size(DST_W_MAX, (uint32_t)-1, &buf_offset),
			  -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);
		ASSERT_EQ(hb_videostitch_calc_outbuf_size(DST_W_MAX, DST_H_MAX, NULL),
			  -HB_VPS_VIDEOSTITCH_NULL_POINTER);

		ASSERT_EQ(hb_videostitch_calc_outbuf_size(1920, 1080, &buf_offset), 0);

		ASSERT_EQ(hb_videostitch_deinit(), 0);
	}
}

TEST_F(VpmSthApiTest, api_test_hb_videostitch_cgp_size)
{
	vio_gtest_info("------- Test case VpmSthApiTest sth_api_test -----\n");
	vpm_test_context ctx;
	int32_t i;
	memset(&ctx, 0x0, sizeof(vpm_test_context));
	ctx.loop_cnt = 1;
	context_info_check(&ctx);
	uint32_t size;

	for (i = 0; i < ctx.loop_cnt; i++) {
		ASSERT_EQ(hb_videostitch_cgp_size(ROI_MAX, &size), -HB_VPS_VIDEOSTITCH_INVALID_STATUS);
		ASSERT_EQ(hb_videostitch_init(), 0);

		ASSERT_EQ(hb_videostitch_cgp_size(ROI_MAX, &size), 0);
		ASSERT_EQ(hb_videostitch_cgp_size(ROI_MAX + 1, &size), -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);
		ASSERT_EQ(hb_videostitch_cgp_size(0, &size), -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);
		ASSERT_EQ(hb_videostitch_cgp_size((uint32_t)-1, &size), -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);
		ASSERT_EQ(hb_videostitch_cgp_size(4, NULL), -HB_VPS_VIDEOSTITCH_NULL_POINTER);

		ASSERT_EQ(hb_videostitch_cgp_size(4, &size), 0);

		ASSERT_EQ(hb_videostitch_deinit(), 0);
	}
}

static int32_t roi_cfg_err_par_gen(roi_cfg_t *roi_cfg, uint32_t index) //生成一个异常的测试参数
{
	int32_t ret = 0;
	switch (index) {
	case 1:
		roi_cfg->src_rect.src0_idx = 5;
		break;
	case 2:
		roi_cfg->src_rect.src1_idx = 5;
		break;
	case 3:
		roi_cfg->src_rect.src0_x = roi_cfg->src_rect.src0_w;
		break;
	case 4:
		roi_cfg->src_rect.src0_y = roi_cfg->src_rect.src0_h;
		break;
	case 5:
		roi_cfg->src_rect.src1_x = roi_cfg->src_rect.src1_w;
		break;
	case 6:
		roi_cfg->src_rect.src1_y = roi_cfg->src_rect.src1_h;
		break;
	case 7:
		roi_cfg->src_rect.src0_w = DST_W_MAX + 1;
		break;
	case 8:
		roi_cfg->src_rect.src0_h = DST_H_MAX + 1;
		break;
	case 9:
		roi_cfg->src_rect.src1_w = DST_W_MAX + 1;
		break;
	case 10:
		roi_cfg->src_rect.src1_h = DST_H_MAX + 1;
		break;

	case 11:
		roi_cfg->dst_rect.dst_xpos = roi_cfg->dst_rect.dst_w;
		break;
	case 12:
		roi_cfg->dst_rect.dst_ypos = roi_cfg->dst_rect.dst_h;
		break;
	case 13:
		roi_cfg->dst_rect.roi_w = ROI_W_MAX + 1;
		break;
	case 14:
		roi_cfg->dst_rect.roi_h = ROI_H_MAX + 1;
		break;
	case 15:
		roi_cfg->dst_rect.dst_xpos = roi_cfg->dst_rect.dst_w - roi_cfg->dst_rect.roi_w + 1;
		break;
	case 16:
		roi_cfg->dst_rect.dst_ypos = roi_cfg->dst_rect.dst_h - roi_cfg->dst_rect.roi_h + 1;
		break;

	case 17:
		roi_cfg->ctrl.mode = 4;
		break;
	case 18:
		roi_cfg->ctrl.mode = (uint32_t)(rand() % 1000 + 6);
		break;
	case 19:
		roi_cfg->ctrl.direct = (uint32_t)(rand() % 1000 + 4);
		break;
	case 20:
		roi_cfg->ctrl.uven = 1;
		roi_cfg->src_rect.src0_x = 1;
		break;
	case 21:
		roi_cfg->ctrl.mode = 0;
		roi_cfg->dst_rect.roi_w = roi_cfg->dst_rect.roi_h + 1;
		break;
	case 22:
		roi_cfg->ctrl.mode = 0;
		roi_cfg->ctrl.margin = 128;
		break;
	case 23:
		roi_cfg->ctrl.mode = 0;
		roi_cfg->ctrl.margin = 0;
		roi_cfg->ctrl.margin_inv = 0;
		break;
	case 24:
		roi_cfg->ctrl.mode = 0;
		roi_cfg->ctrl.margin = 1;
		roi_cfg->ctrl.margin_inv = 0;
		break;

	case 25:
		roi_cfg->src_gain.src0_gain_y = 2048;
		break;
	case 26:
		roi_cfg->src_gain.src1_gain_y = 2048;
		break;
	case 27:
		roi_cfg->src_gain.src0_gain_u = 2048;
		break;
	case 28:
		roi_cfg->src_gain.src1_gain_u = 2048;
		break;
	case 29:
		roi_cfg->src_gain.src0_gain_v = 2048;
		break;
	case 30:
		roi_cfg->src_gain.src1_gain_v = 2048;
		break;
	default:
		ret = -1;
		break;
	}
	return ret;
}

TEST_F(VpmSthApiTest, api_test_hb_videostitch_set_cfg)
{
	vio_gtest_info("------- Test case VpmSthApiTest sth_api_test -----\n");
	stitch_resource_t stitch_res;
	int32_t i, loop;
	memset(&stitch_res.ctx, 0x0, sizeof(vpm_test_context));
	context_info_check(&stitch_res.ctx);
	hbn_vnode_image_t dst_img;
	hbn_vnode_image_t src_img[4];

	ASSERT_EQ(stitch_cfg_parser(stitch_cfg, &stitch_res), 0);
	uint32_t roinum = stitch_res.roi_num;
	roi_cfg_t *roi_cfg = stitch_res.roi_cfg;
	cgp_addr_t *cgp_addr = &(stitch_res.cgp_addr);
	lut_table_t *lut_table = &(stitch_res.lut_table);
	frameinfo_t *frameinfo = &(stitch_res.src_img);
	frame_t dst_frame;
	sth_mode_ctrl_t mode_ctrl;
	memset(&mode_ctrl, 0, sizeof(sth_mode_ctrl_t));
	memset(&dst_frame, 0, sizeof(frame_t));
	frameinfo->frame_num = stitch_res.src_nums;
	hb_mem_common_buf_t alpha_buffer;
	hb_mem_common_buf_t beta_buffer;

	for (i = 0; i < (int32_t)stitch_res.src_nums; i++) {
		alloc_graphic_buffer(&src_img[i], stitch_res.src_w[i], stitch_res.src_h[i], 1, (int32_t)MEM_PIX_FMT_NV12);
		read_yuv420_file(stitch_res.test_image_file[i], (char *)src_img[i].buffer.virt_addr[0],
				 (char *)src_img[i].buffer.virt_addr[1], (uint32_t)src_img[i].buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[0], src_img[i].buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[1], src_img[i].buffer.size[1]);
		vio_gtest_info("frame[%d]vaddr0=%llx ,paddr0=%llx \n", i, (uint64_t)(uintptr_t)(src_img[i].buffer.virt_addr[0]),
			       src_img[i].buffer.phys_addr[0]);
		vio_gtest_info("frame[%d]vaddr1=%llx ,paddr1=%llx \n", i, (uint64_t)(uintptr_t)(src_img[i].buffer.virt_addr[0]),
			       src_img[i].buffer.phys_addr[1]);
		frameinfo->frame[i].pic_id = 0;
		frameinfo->frame[i].buf_index = 0;
		frameinfo->frame[i].virt_y_addr = (char *)src_img[i].buffer.virt_addr[0];
		frameinfo->frame[i].virt_uv_addr = (char *)src_img[i].buffer.virt_addr[1];
	}

	if (stitch_res.alpha_file_size != 0) {
		alloc_com_buffer(&alpha_buffer, stitch_res.alpha_file_size, 1);
		int32_t ret = load_file_2_buff(stitch_res.alpha_file, (char *)alpha_buffer.virt_addr, (int32_t)stitch_res.alpha_file_size);
		if (ret == -1)
			vio_gtest_info("load file to buffer failed\n");
		hb_mem_flush_buf_with_vaddr((uint64_t)alpha_buffer.virt_addr, stitch_res.alpha_file_size);
		lut_table->alpha_lut_table.pa_lut = alpha_buffer.phys_addr;
		lut_table->alpha_lut_table.lut_parameter = (char *)alpha_buffer.virt_addr;
		lut_table->alpha_lut_table.size = stitch_res.alpha_file_size;
	}
	if (stitch_res.beta_file_size != 0) {
		alloc_com_buffer(&beta_buffer, stitch_res.beta_file_size, 1);
		int32_t ret = load_file_2_buff(stitch_res.beta_file, (char *)beta_buffer.virt_addr, (int32_t)stitch_res.beta_file_size);
		if (ret == -1)
			vio_gtest_info("load file to buffer failed\n");
		hb_mem_flush_buf_with_vaddr((uint64_t)beta_buffer.virt_addr, stitch_res.beta_file_size);
		lut_table->beta_lut_table.pa_lut = beta_buffer.phys_addr;
		lut_table->beta_lut_table.lut_parameter = (char *)beta_buffer.virt_addr;
		lut_table->beta_lut_table.size = stitch_res.beta_file_size;
	}

	alloc_graphic_buffer(&dst_img, stitch_res.out_w, stitch_res.out_h, 1, (int32_t)MEM_PIX_FMT_NV12);
	hb_mem_flush_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[0], dst_img.buffer.size[0]);
	hb_mem_flush_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[1], dst_img.buffer.size[1]);

	dst_frame.virt_y_addr = (char *)dst_img.buffer.virt_addr[0];
	dst_frame.virt_uv_addr = (char *)dst_img.buffer.virt_addr[1];
	for (loop = 0; loop < stitch_res.ctx.loop_cnt; loop++) {
		ASSERT_EQ(hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, lut_table, NULL), -HB_VPS_VIDEOSTITCH_INVALID_STATUS);
		ASSERT_EQ(hb_videostitch_init(), 0);
		ASSERT_EQ(hb_videostitch_set_cfg(mode_ctrl, roinum, NULL, lut_table, NULL), -HB_VPS_VIDEOSTITCH_NULL_POINTER);
		ASSERT_EQ(hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, NULL, NULL), -HB_VPS_VIDEOSTITCH_NULL_POINTER);
		//normal case
		ASSERT_EQ(hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, lut_table, NULL), 0);
		ASSERT_EQ(hb_videostitch_blending_process(frameinfo->frame_num, frameinfo->frame, &dst_frame), 0);

		//test mode_ctrl
		sth_mode_ctrl_t tmp_mode_ctrl;
		tmp_mode_ctrl.working_mode = STITCH_MODE_INTERNAL_BUF;	//change mode，不允许修改工作模式，必须先deinit
		tmp_mode_ctrl.obuf_num = 4;
		ASSERT_EQ(hb_videostitch_set_cfg(tmp_mode_ctrl, roinum, roi_cfg, lut_table, NULL),
			  -HB_VPS_VIDEOSTITCH_INVALID_WORK_MODE);
		ASSERT_EQ(hb_videostitch_deinit(), 0);
		ASSERT_EQ(hb_videostitch_init(), 0);
		tmp_mode_ctrl.working_mode = 2;
		ASSERT_EQ(hb_videostitch_set_cfg(tmp_mode_ctrl, roinum, roi_cfg, lut_table, NULL),
			  -HB_VPS_VIDEOSTITCH_INVALID_WORK_MODE);
		tmp_mode_ctrl.working_mode = STITCH_MODE_INTERNAL_BUF;
		tmp_mode_ctrl.obuf_num = 0;		//buf数量异常测试
		ASSERT_EQ(hb_videostitch_set_cfg(tmp_mode_ctrl, roinum, roi_cfg, lut_table, NULL),
			  -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);
		tmp_mode_ctrl.obuf_num = 33;  //最大buf数量异常测试
		ASSERT_EQ(hb_videostitch_set_cfg(tmp_mode_ctrl, roinum, roi_cfg, lut_table, NULL),
			  -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);

		ASSERT_EQ(hb_videostitch_deinit(), 0);
		ASSERT_EQ(hb_videostitch_init(), 0);
		tmp_mode_ctrl.working_mode = STITCH_MODE_INTERNAL_BUF;
		tmp_mode_ctrl.obuf_num = 32;	//最大buf数量测试
		ASSERT_EQ(hb_videostitch_set_cfg(tmp_mode_ctrl, roinum, roi_cfg, lut_table, NULL), 0);

		ASSERT_EQ(hb_videostitch_deinit(), 0);
		ASSERT_EQ(hb_videostitch_init(), 0);

		//test change output size
		roi_cfg_t t_roi_cfg[ROI_MAX];
		memcpy(t_roi_cfg, roi_cfg, sizeof(roi_cfg_t) * roinum);
		ASSERT_EQ(hb_videostitch_set_cfg(tmp_mode_ctrl, roinum, t_roi_cfg, lut_table, NULL), 0);
		t_roi_cfg[0].dst_rect.dst_w -= 1;
		ASSERT_EQ(hb_videostitch_set_cfg(tmp_mode_ctrl, roinum, t_roi_cfg, lut_table, NULL),
				-HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);
		memcpy(t_roi_cfg, roi_cfg, sizeof(roi_cfg_t) * roinum);
		t_roi_cfg[0].dst_rect.dst_h += 1;
		ASSERT_EQ(hb_videostitch_set_cfg(tmp_mode_ctrl, roinum, t_roi_cfg, lut_table, NULL),
				-HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);
		// test diff output size
		memcpy(t_roi_cfg, roi_cfg, sizeof(roi_cfg_t) * roinum);
		t_roi_cfg[1].dst_rect.dst_h += 1;
		ASSERT_EQ(hb_videostitch_set_cfg(tmp_mode_ctrl, roinum, t_roi_cfg, lut_table, NULL),
				-HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);
		memcpy(t_roi_cfg, roi_cfg, sizeof(roi_cfg_t) * roinum);
		ASSERT_EQ(hb_videostitch_set_cfg(tmp_mode_ctrl, roinum, t_roi_cfg, lut_table, NULL), 0);
		ASSERT_EQ(hb_videostitch_deinit(), 0);
		ASSERT_EQ(hb_videostitch_init(), 0);

		memcpy(t_roi_cfg, roi_cfg, sizeof(roi_cfg_t) * roinum);
		roi_cfg_err_par_gen(&t_roi_cfg[0], 17);
		ASSERT_EQ(hb_videostitch_set_cfg(mode_ctrl, roinum, t_roi_cfg, lut_table, NULL),
				-HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);

		//normal case
		ASSERT_EQ(hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, lut_table, NULL), 0);
		ASSERT_EQ(hb_videostitch_blending_process(frameinfo->frame_num, frameinfo->frame, &dst_frame), 0);

		//test roinum
		ASSERT_EQ(hb_videostitch_set_cfg(mode_ctrl, ROI_MAX + 1, roi_cfg, lut_table, NULL),
			  -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);
		ASSERT_EQ(hb_videostitch_set_cfg(mode_ctrl, 0, roi_cfg, lut_table, NULL),
			  -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);

		//test roi_cfg
		for (i = 1; i < 10000; i++) {
			uint32_t roi_index = rand() % roinum; //随机选个ROI，测试其异常配置
			memcpy(t_roi_cfg, roi_cfg, sizeof(roi_cfg_t) * roinum);
			if (roi_cfg_err_par_gen(&t_roi_cfg[roi_index], (uint32_t)i) < 0)
				break;
			// ASSERT_LT(hb_videostitch_process(roinum, t_roi_cfg, frameinfo, &result_addr, cgp_addr, lut_table), 0);
			ASSERT_EQ(hb_videostitch_set_cfg(mode_ctrl, roinum, t_roi_cfg, lut_table, NULL),
				  -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);
		}

		//test lut_table
		lut_table_t tmp_lut_table;
		memcpy(&tmp_lut_table, lut_table, sizeof(lut_table_t));
		tmp_lut_table.alpha_lut_table.size -= 1;
		ASSERT_EQ(hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, &tmp_lut_table, NULL),
			  -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);
		memcpy(&tmp_lut_table, lut_table, sizeof(lut_table_t));
		tmp_lut_table.alpha_lut_table.lut_parameter = 0;
		ASSERT_EQ(hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, &tmp_lut_table, NULL),
			  -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);
		tmp_lut_table.alpha_lut_table.lut_parameter = (char*)0xfff;
		ASSERT_EQ(hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, &tmp_lut_table, NULL),
			  -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);
		memcpy(&tmp_lut_table, lut_table, sizeof(lut_table_t));
		tmp_lut_table.beta_lut_table.lut_parameter = (char*)0xfff;
		ASSERT_EQ(hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, &tmp_lut_table, NULL),
			  -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);
		//normal case
		ASSERT_EQ(hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, lut_table, NULL), 0);
		ASSERT_EQ(hb_videostitch_blending_process(frameinfo->frame_num, frameinfo->frame, &dst_frame), 0);

		ASSERT_EQ(hb_videostitch_deinit(), 0);
	}
}

TEST_F(VpmSthApiTest, api_test_hb_videostitch_blending_process)
{
	vio_gtest_info("------- Test case VpmSthApiTest sth_api_test -----\n");
	stitch_resource_t stitch_res;
	int32_t i;
	uint32_t size;
	buffer_offset_t buf_offset;
	memset(&stitch_res, 0x0, sizeof(stitch_resource_t));
	context_info_check(&stitch_res.ctx);
	hbn_vnode_image_t dst_img;
	hbn_vnode_image_t src_img[4];

	ASSERT_EQ(stitch_cfg_parser(stitch_cfg, &stitch_res), 0);
	uint32_t roinum = stitch_res.roi_num;
	roi_cfg_t *roi_cfg = stitch_res.roi_cfg;
	cgp_addr_t *cgp_addr = &(stitch_res.cgp_addr);
	lut_table_t *lut_table = &(stitch_res.lut_table);
	frameinfo_t *frameinfo = &(stitch_res.src_img);
	sth_mode_ctrl_t mode_ctrl;
	frameinfo->frame_num = stitch_res.src_nums;
	frame_t dst_frame;
	memset(&mode_ctrl, 0x0, sizeof(sth_mode_ctrl_t));
	memset(&dst_frame, 0x0, sizeof(frame_t));
	hb_mem_common_buf_t alpha_buffer;
	hb_mem_common_buf_t beta_buffer;

	for (i = 0; i < (int32_t)stitch_res.src_nums; i++) {
		alloc_graphic_buffer(&src_img[i], stitch_res.src_w[i], stitch_res.src_h[i], 1, (int32_t)MEM_PIX_FMT_NV12);
		read_yuv420_file(stitch_res.test_image_file[i], (char *)src_img[i].buffer.virt_addr[0],
				 (char *)src_img[i].buffer.virt_addr[1], (uint32_t)src_img[i].buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[0], src_img[i].buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[1], src_img[i].buffer.size[1]);
		vio_gtest_info("frame[%d]vaddr0=%llx ,paddr0=%llx \n", i, (uint64_t)(uintptr_t)(src_img[i].buffer.virt_addr[0]),
			       src_img[i].buffer.phys_addr[0]);
		vio_gtest_info("frame[%d]vaddr1=%llx ,paddr1=%llx \n", i, (uint64_t)(uintptr_t)(src_img[i].buffer.virt_addr[0]),
			       src_img[i].buffer.phys_addr[1]);
		frameinfo->frame[i].pic_id = 0;
		frameinfo->frame[i].buf_index = 0;
		frameinfo->frame[i].virt_y_addr = (char *)src_img[i].buffer.virt_addr[0];
		frameinfo->frame[i].virt_uv_addr = (char *)src_img[i].buffer.virt_addr[1];
	}

	if (stitch_res.alpha_file_size != 0) {
		alloc_com_buffer(&alpha_buffer, stitch_res.alpha_file_size, 1);
		load_file_2_buff(stitch_res.alpha_file, (char *)alpha_buffer.virt_addr, (int32_t)stitch_res.alpha_file_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)alpha_buffer.virt_addr, stitch_res.alpha_file_size);
		lut_table->alpha_lut_table.pa_lut = alpha_buffer.phys_addr;
		lut_table->alpha_lut_table.lut_parameter = (char *)alpha_buffer.virt_addr;
		lut_table->alpha_lut_table.size = stitch_res.alpha_file_size;
	}
	if (stitch_res.beta_file_size != 0) {
		alloc_com_buffer(&beta_buffer, stitch_res.beta_file_size, 1);
		load_file_2_buff(stitch_res.beta_file, (char *)beta_buffer.virt_addr, (int32_t)stitch_res.beta_file_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)beta_buffer.virt_addr, stitch_res.beta_file_size);
		lut_table->beta_lut_table.pa_lut = beta_buffer.phys_addr;
		lut_table->beta_lut_table.lut_parameter = (char *)beta_buffer.virt_addr;
		lut_table->beta_lut_table.size = stitch_res.beta_file_size;
	}

	alloc_graphic_buffer(&dst_img, stitch_res.out_w, stitch_res.out_h, 1, MEM_PIX_FMT_NV12);
	hb_mem_flush_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[0], dst_img.buffer.size[0]);
	hb_mem_flush_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[1], dst_img.buffer.size[1]);

	dst_frame.virt_y_addr = (char *)dst_img.buffer.virt_addr[0];
	dst_frame.virt_uv_addr = (char *)dst_img.buffer.virt_addr[1];

	for (i = 0; i < stitch_res.ctx.loop_cnt; i++) {
		ASSERT_EQ(hb_videostitch_blending_process(frameinfo->frame_num, frameinfo->frame, &dst_frame),
			  -HB_VPS_VIDEOSTITCH_INVALID_STATUS);
		ASSERT_EQ(hb_videostitch_init(), 0);
		ASSERT_EQ(hb_videostitch_blending_process(frameinfo->frame_num, frameinfo->frame, &dst_frame),
			  -HB_VPS_VIDEOSTITCH_INVALID_STATUS);
		ASSERT_EQ(hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, lut_table, NULL), 0);
		ASSERT_EQ(hb_videostitch_cgp_size(ROI_MAX, &size), 0);
		ASSERT_EQ(hb_videostitch_calc_outbuf_size(DST_W_MAX, DST_H_MAX, &buf_offset), 0);
		ASSERT_EQ(hb_videostitch_blending_process(frameinfo->frame_num, frameinfo->frame, &dst_frame),
			  0); // normal case
		ASSERT_EQ(hb_videostitch_blending_process(frameinfo->frame_num, frameinfo->frame, &dst_frame),
			  0); // normal case
		ASSERT_EQ(hb_videostitch_cgp_size(ROI_MAX, &size), 0);
		ASSERT_EQ(hb_videostitch_calc_outbuf_size(DST_W_MAX, DST_H_MAX, &buf_offset), 0);
		ASSERT_EQ(hb_videostitch_blending_process(FRAME_MAX + 1, frameinfo->frame, &dst_frame),
			  -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);
		ASSERT_EQ(hb_videostitch_blending_process(frameinfo->frame_num, NULL, &dst_frame),
			  -HB_VPS_VIDEOSTITCH_NULL_POINTER);
		ASSERT_EQ(hb_videostitch_blending_process(frameinfo->frame_num, frameinfo->frame, NULL),
			  -HB_VPS_VIDEOSTITCH_NULL_POINTER);

		frame_t tmp_src_frame[FRAME_MAX];
		memcpy(tmp_src_frame, frameinfo->frame, sizeof(frame_t) * FRAME_MAX);
		//invalid buf index
		tmp_src_frame[0].buf_index = 1000;
		ASSERT_EQ(hb_videostitch_blending_process(frameinfo->frame_num, tmp_src_frame, &dst_frame),
			  -HB_VPS_VIDEOSTITCH_SEND_SRC_FRAME_FAILD);
		//invalid frame addr
		memcpy(tmp_src_frame, frameinfo->frame, sizeof(frame_t) * FRAME_MAX);
		tmp_src_frame[0].virt_y_addr = (char *)3;
		ASSERT_EQ(hb_videostitch_blending_process(frameinfo->frame_num, tmp_src_frame, &dst_frame),
			  -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);
		memcpy(tmp_src_frame, frameinfo->frame, sizeof(frame_t) * FRAME_MAX);
		tmp_src_frame[0].virt_y_addr = (char *)alpha_buffer.virt_addr;
		tmp_src_frame[0].virt_uv_addr = (char *)3;
		ASSERT_EQ(hb_videostitch_blending_process(frameinfo->frame_num, tmp_src_frame, &dst_frame),
			  -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);

		//invalid frame addr
		frame_t tmp_dst_frame;
		tmp_dst_frame.virt_y_addr = 0;
		ASSERT_EQ(hb_videostitch_blending_process(frameinfo->frame_num, frameinfo->frame, &tmp_dst_frame),
			  -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);

		ASSERT_EQ(hb_videostitch_blending_process(frameinfo->frame_num, frameinfo->frame, &dst_frame),
			  0); // normal case
		ASSERT_EQ(hb_videostitch_deinit(), 0);
	}
}

TEST_F(VpmSthApiTest, api_test_hb_videostitch_releaseframe)
{
	vio_gtest_info("------- Test case VpmSthApiTest sth_api_test -----\n");
	stitch_resource_t stitch_res;
	int32_t i;
	memset(&stitch_res, 0x0, sizeof(stitch_resource_t));
	context_info_check(&stitch_res.ctx);
	hbn_vnode_image_t dst_img;
	hbn_vnode_image_t src_img[4];

	ASSERT_EQ(stitch_cfg_parser(stitch_cfg, &stitch_res), 0);
	uint32_t roinum = stitch_res.roi_num;
	roi_cfg_t *roi_cfg = stitch_res.roi_cfg;
	cgp_addr_t *cgp_addr = &(stitch_res.cgp_addr);
	lut_table_t *lut_table = &(stitch_res.lut_table);
	frameinfo_t *frameinfo = &(stitch_res.src_img);
	sth_mode_ctrl_t mode_ctrl;
	frameinfo->frame_num = stitch_res.src_nums;
	frame_t dst_frame;
	memset(&mode_ctrl, 0x0, sizeof(sth_mode_ctrl_t));
	memset(&dst_frame, 0x0, sizeof(frame_t));
	hb_mem_common_buf_t alpha_buffer;
	hb_mem_common_buf_t beta_buffer;

	for (i = 0; i < (int32_t)stitch_res.src_nums; i++) {
		alloc_graphic_buffer(&src_img[i], stitch_res.src_w[i], stitch_res.src_h[i], 1, MEM_PIX_FMT_NV12);
		read_yuv420_file(stitch_res.test_image_file[i], (char *)src_img[i].buffer.virt_addr[0],
				 (char *)src_img[i].buffer.virt_addr[1], src_img[i].buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[0], src_img[i].buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[1], src_img[i].buffer.size[1]);
		vio_gtest_info("frame[%d]vaddr0=%llx ,paddr0=%llx \n", i, (uint64_t)(uintptr_t)(src_img[i].buffer.virt_addr[0]),
			       src_img[i].buffer.phys_addr[0]);
		vio_gtest_info("frame[%d]vaddr1=%llx ,paddr1=%llx \n", i, (uint64_t)(uintptr_t)(src_img[i].buffer.virt_addr[0]),
			       src_img[i].buffer.phys_addr[1]);
		frameinfo->frame[i].pic_id = 0;
		frameinfo->frame[i].buf_index = 0;
		frameinfo->frame[i].virt_y_addr = (char *)src_img[i].buffer.virt_addr[0];
		frameinfo->frame[i].virt_uv_addr = (char *)src_img[i].buffer.virt_addr[1];
	}

	if (stitch_res.alpha_file_size != 0) {
		alloc_com_buffer(&alpha_buffer, stitch_res.alpha_file_size, 1);
		load_file_2_buff(stitch_res.alpha_file, (char *)alpha_buffer.virt_addr, stitch_res.alpha_file_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)alpha_buffer.virt_addr, stitch_res.alpha_file_size);
		lut_table->alpha_lut_table.pa_lut = alpha_buffer.phys_addr;
		lut_table->alpha_lut_table.lut_parameter = (char *)alpha_buffer.virt_addr;
		lut_table->alpha_lut_table.size = stitch_res.alpha_file_size;
	}
	if (stitch_res.beta_file_size != 0) {
		alloc_com_buffer(&beta_buffer, stitch_res.beta_file_size, 1);
		load_file_2_buff(stitch_res.beta_file, (char *)beta_buffer.virt_addr, stitch_res.beta_file_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)beta_buffer.virt_addr, stitch_res.beta_file_size);
		lut_table->beta_lut_table.pa_lut = beta_buffer.phys_addr;
		lut_table->beta_lut_table.lut_parameter = (char *)beta_buffer.virt_addr;
		lut_table->beta_lut_table.size = stitch_res.beta_file_size;
	}

	for (i = 0; i < stitch_res.ctx.loop_cnt; i++) {
		ASSERT_EQ(hb_videostitch_releaseframe(&dst_frame), -HB_VPS_VIDEOSTITCH_INVALID_STATUS);

		ASSERT_EQ(hb_videostitch_init(), 0);
		mode_ctrl.working_mode = STITCH_MODE_EXTERNAL_BUF;
		mode_ctrl.obuf_num = 5;
		ASSERT_EQ(hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, lut_table, NULL), 0);
		alloc_graphic_buffer(&dst_img, stitch_res.out_w, stitch_res.out_h, 1, MEM_PIX_FMT_NV12);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[0], dst_img.buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[1], dst_img.buffer.size[1]);

		dst_frame.virt_y_addr = (char *)dst_img.buffer.virt_addr[0];
		dst_frame.virt_uv_addr = (char *)dst_img.buffer.virt_addr[1];
		ASSERT_EQ(hb_videostitch_blending_process(frameinfo->frame_num, frameinfo->frame, &dst_frame), 0);
		ASSERT_EQ(hb_videostitch_releaseframe(&dst_frame),
			  -HB_VPS_VIDEOSTITCH_INVALID_WORK_MODE); //未使用内部buf， 释放buf
		ASSERT_EQ(hb_videostitch_deinit(), 0);

		ASSERT_EQ(hb_videostitch_init(), 0);
		mode_ctrl.working_mode = STITCH_MODE_INTERNAL_BUF;
		mode_ctrl.obuf_num = 5;
		ASSERT_EQ(hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, lut_table, NULL), 0);
		ASSERT_EQ(hb_videostitch_releaseframe(&dst_frame), -HB_VPS_VIDEOSTITCH_FREE_OUT_FRAME_FAILD); //未先process
		ASSERT_EQ(hb_videostitch_blending_process(frameinfo->frame_num, frameinfo->frame, &dst_frame),
			  0); // normal case
		ASSERT_EQ(hb_videostitch_releaseframe(&dst_frame), 0); //normal test
		ASSERT_EQ(hb_videostitch_releaseframe(NULL), -HB_VPS_VIDEOSTITCH_NULL_POINTER);
		ASSERT_EQ(hb_videostitch_releaseframe(&dst_frame),
			  -HB_VPS_VIDEOSTITCH_FREE_OUT_FRAME_FAILD); //repeat release
		frame_t tmp_dst_frame;
		memcpy(&tmp_dst_frame, &dst_frame, sizeof(frame_t));
		tmp_dst_frame.buf_index = 1;
		ASSERT_EQ(hb_videostitch_releaseframe(&tmp_dst_frame), -HB_VPS_VIDEOSTITCH_FREE_OUT_FRAME_FAILD);

		memcpy(&tmp_dst_frame, &dst_frame, sizeof(frame_t));
		tmp_dst_frame.buf_index = 100;
		ASSERT_EQ(hb_videostitch_releaseframe(&tmp_dst_frame), -HB_VPS_VIDEOSTITCH_FREE_OUT_FRAME_FAILD);

		memcpy(&tmp_dst_frame, &dst_frame, sizeof(frame_t));
		tmp_dst_frame.virt_y_addr = 0;
		ASSERT_EQ(hb_videostitch_releaseframe(&tmp_dst_frame), -HB_VPS_VIDEOSTITCH_INVALID_PARAMETER);
		ASSERT_EQ(hb_videostitch_deinit(), 0);
	}
}



TEST_F(VpmSthApiTest, api_test_sthInit)
{
	hbn_vnode_handle_t handle ;
	vpm_test_context ctx;
	context_info_check(&ctx);

	for (int i = 0; i < ctx.loop_cnt; i++) {
		handle = sthInit(0);
		ASSERT_GT(handle, 0);
		ASSERT_EQ(sthDeinit(handle), 0);
		ASSERT_LT(sthInit(1), 0);
		ASSERT_LT(sthInit(-1), 0);
	}
	for (int i = 0; i < 5; ++i) {
		ASSERT_GT(sthInit(0), 0);
	}
	ASSERT_LT(sthInit(0), 0);
}


TEST_F(VpmSthApiTest, api_test_sthDeinit)
{
	hbn_vnode_handle_t handle ;
	vpm_test_context ctx;
	context_info_check(&ctx);

	for (int i = 0; i < ctx.loop_cnt; i++) {
		ASSERT_LT(sthDeinit(-1), 0);
		handle = sthInit(0);
		ASSERT_GT(handle, 0);
		ASSERT_EQ(sthDeinit(handle), 0);
		ASSERT_LT(sthDeinit(handle), 0);
		ASSERT_LT(sthDeinit(0), 0);
	}
}


void sth_init_attr_1080p(sthAttr *sthattr)
{
	uint32_t src1_index = 0, src0_index = 0;

	sthattr->base_attr.img_nums = 4;
	sthattr->inch_attr[0].width = 2000;
	sthattr->inch_attr[0].height = 2000;
	sthattr->inch_attr[1].width = 2000;
	sthattr->inch_attr[1].height = 2000;
	sthattr->inch_attr[2].width = 2000;
	sthattr->inch_attr[2].height = 2000;
	sthattr->inch_attr[3].width = 2000;
	sthattr->inch_attr[3].height = 2000;
	sthattr->inch_attr[0].strid[0] = 2000;
	sthattr->inch_attr[0].strid[1] = 2000;
	sthattr->inch_attr[1].strid[0] = 2000;
	sthattr->inch_attr[1].strid[1] = 2000;
	sthattr->inch_attr[2].strid[0] = 2000;
	sthattr->inch_attr[2].strid[1] = 2000;
	sthattr->inch_attr[3].strid[0] = 2000;
	sthattr->inch_attr[3].strid[1] = 2000;
	sthattr->och_attr.width = 1920;
	sthattr->och_attr.height = 1080;
	sthattr->och_attr.strid[0] = 1920;
	sthattr->och_attr.strid[1] = 1920;
	sthattr->base_attr.roi_nums = 12;

	for (int i = 0; i < ROI_MAX; i++) {
		// src0 src1 dst ctl src01_yuv_gain
		sthattr->base_attr.blending[i].roi_index = i;
		sthattr->base_attr.blending[i].blending_mode = 1;
		src0_index = sthattr->base_attr.blending[i].src0_index = 0 + i % 4;
		src1_index = sthattr->base_attr.blending[i].src1_index = 1;
		sthattr->base_attr.blending[i].uv_en = 1;
		sthattr->base_attr.blending[i].direct = 0;
		sthattr->base_attr.blending[i].margin = 0;
		sthattr->base_attr.blending[i].margin_inv = 128;
		sthattr->base_attr.blending[i].gain_src0_yuv[0] = 256;
		sthattr->base_attr.blending[i].gain_src1_yuv[0] = 256;
		sthattr->base_attr.blending[i].gain_src0_yuv[1] = 256;
		sthattr->base_attr.blending[i].gain_src1_yuv[1] = 256;
		sthattr->base_attr.blending[i].gain_src0_yuv[2] = 256;
		sthattr->base_attr.blending[i].gain_src1_yuv[2] = 256;
		sthattr->inch_attr[src0_index].rois[i].roi_index = i;
		sthattr->inch_attr[src0_index].rois[i].roi_x = 0;
		sthattr->inch_attr[src0_index].rois[i].roi_y = 0;
		sthattr->inch_attr[src0_index].rois[i].roi_w = 100;
		sthattr->inch_attr[src0_index].rois[i].roi_h = 540;
		sthattr->inch_attr[src1_index].rois[i].roi_index = i;
		sthattr->inch_attr[src1_index].rois[i].roi_x = 0;
		sthattr->inch_attr[src1_index].rois[i].roi_y = 0;
		sthattr->inch_attr[src1_index].rois[i].roi_w = 100;
		sthattr->inch_attr[src1_index].rois[i].roi_h = 100;
		sthattr->och_attr.rois[i].roi_index = i;
		sthattr->och_attr.rois[i].roi_x = 0;
		sthattr->och_attr.rois[i].roi_y = 0;
		sthattr->och_attr.rois[i].roi_w = 100;
		sthattr->och_attr.rois[i].roi_h = 100;
	}
}





TEST_F(VpmSthApiTest, api_test_sthProcessImage)
{
	int32_t i, loop, ret;
	int32_t src_nums;
	int32_t size;
	hbn_vnode_handle_t sth_handle;
	hb_mem_common_buf_t src_img[4] = { 0 };
	hb_mem_common_buf_t dst_img = { 0 };
	void *outbufferY = {NULL};
	void *outbufferUv = {NULL};
	void *inputbufferY[4] = {NULL};
	void *inputbufferUv[4] = {NULL};
	vpm_test_context ctx;

	sthAttr sthattr;
	hb_mem_common_buf_t alpha_buffer = {0};
	hb_mem_common_buf_t beta_buffer = {0};
	struct stitch_base_attr *base_attr = &sthattr.base_attr;
	char name[64] = { 0 };
	int32_t alpha_file_size, beta_file_size;

	char test_image_file[STITCH_MAX_SRC_NUM][100]= {
		{"/app/testcase/S09_VPS/testsuite/res/stitch/bingbg01_w2000_h2000.yuv"},
		{"/app/testcase/S09_VPS/testsuite/res/stitch/bingbg02_w2000_h2000.yuv"},
		{"/app/testcase/S09_VPS/testsuite/res/stitch/bingbg03_w2000_h2000.yuv"},
		{"/app/testcase/S09_VPS/testsuite/res/stitch/bingbg04_w2000_h2000.yuv"},
	};
	char alpha_beta_file[2][100] = {
		{"/app/testcase/S09_VPS/testsuite/res/stitch/alpha_lut_1080p.bin"},
		{"/app/testcase/S09_VPS/testsuite/res/stitch/beta_lut_1080p.bin"},
	};

	context_info_check(&ctx);
	memset(&sthattr, 0, sizeof(sthAttr));
	sth_init_attr_1080p(&sthattr);
	src_nums = sthattr.base_attr.img_nums;
	alpha_file_size = 1310400;
	beta_file_size = 583200;

	for (i = 0; i < src_nums; i++) {
		size = sthattr.inch_attr[i].width * sthattr.inch_attr[i].height;
		alloc_com_buffer(&src_img[i], size*3/2, 1);
		read_yuv420_file(test_image_file[i], (char *)src_img[i].virt_addr,
					(char *)(src_img[i].virt_addr + size), size);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].virt_addr, src_img[i].size);
		inputbufferY[i] = (void*)src_img[i].virt_addr;
		inputbufferUv[i] = (void*)(src_img[i].virt_addr + size);
	}

	if (alpha_file_size != 0) {
		alloc_com_buffer(&alpha_buffer, alpha_file_size, 1);
		(void)load_file_2_buff(alpha_beta_file[0], (char *)alpha_buffer.virt_addr, alpha_file_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)alpha_buffer.virt_addr, alpha_file_size);
	}
	if (beta_file_size != 0) {
		alloc_com_buffer(&beta_buffer, beta_file_size, 1);
		(void)load_file_2_buff(alpha_beta_file[1], (char *)beta_buffer.virt_addr, beta_file_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)beta_buffer.virt_addr, beta_file_size);
	}
	base_attr->alpha_lut.share_id = alpha_buffer.share_id;
	base_attr->alpha_lut.size = alpha_file_size;
	base_attr->beta_lut.share_id = beta_buffer.share_id;
	base_attr->beta_lut.size = beta_file_size;
	size = sthattr.och_attr.width * sthattr.och_attr.height;
	alloc_com_buffer(&dst_img, size*3/2, 1);
	hb_mem_flush_buf_with_vaddr((uint64_t)dst_img.virt_addr, size*3/2);
	outbufferY = (void*)dst_img.virt_addr;
	outbufferUv = (void*)(dst_img.virt_addr + size);

	for (auto loop = 0; loop < ctx.loop_cnt; loop++) {
		sth_handle = -1;
		// test invalid handle
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &sthattr, outbufferY, outbufferUv), 0);

		// normal test
		sth_handle = sthInit(0);
		ASSERT_EQ(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &sthattr, outbufferY, outbufferUv), 0);

		//test invalid inputbufferY inputbufferUv
		void *tmp_inputbufferY[4];
		void *tmp_inputbufferUv[4];
		for (int ch = 0; ch < 4; ch++) {
			memcpy(tmp_inputbufferY, inputbufferY, sizeof(inputbufferY));
			tmp_inputbufferY[ch] = NULL;
			ASSERT_LT(sthProcessImage(sth_handle, tmp_inputbufferY, inputbufferUv, &sthattr, outbufferY, outbufferUv), 0);
			tmp_inputbufferY[ch] = (void *)(rand() % 77777);
			ASSERT_LT(sthProcessImage(sth_handle, tmp_inputbufferY, inputbufferUv, &sthattr, outbufferY, outbufferUv), 0);
			memcpy(tmp_inputbufferUv, inputbufferUv, sizeof(inputbufferUv));
			tmp_inputbufferUv[ch] = NULL;
			ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, tmp_inputbufferUv, &sthattr, outbufferY, outbufferUv), 0);
			tmp_inputbufferUv[ch] = (void *)(rand() % 77777);
			ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, tmp_inputbufferUv, &sthattr, outbufferY, outbufferUv), 0);
		}

		//test invalid outbufferY outbufferUv
		void *tmp_outbufferY;
		void *tmp_outbufferUv;
		tmp_outbufferY = NULL;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &sthattr, tmp_outbufferY, outbufferUv), 0);
		tmp_outbufferY = (void *)(rand() % 77777);
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &sthattr, tmp_outbufferY, outbufferUv), 0);
		tmp_outbufferUv = NULL;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &sthattr, outbufferY, tmp_outbufferUv), 0);
		tmp_outbufferUv = (void *)(rand() % 77777);
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &sthattr, outbufferY, tmp_outbufferUv), 0);


		sthAttr tmp_sthattr;
		// test invalid roi num
		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.base_attr.roi_nums = 0;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		tmp_sthattr.base_attr.roi_nums = 13;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);

		// test invalid img num
		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.base_attr.img_nums = 0;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		tmp_sthattr.base_attr.img_nums = 5;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);

		// test invalid lut size
		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.base_attr.alpha_lut.size = 0;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.base_attr.beta_lut.size = 0;
		tmp_sthattr.base_attr.blending->blending_mode = 2;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);

		// test invalid share_id
		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.base_attr.alpha_lut.share_id = 0;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.base_attr.beta_lut.share_id = 0;
		tmp_sthattr.base_attr.blending->blending_mode = 2;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);

		// test invalid offset  todo
		// memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		// tmp_sthattr.base_attr.alpha_lut.offset = tmp_sthattr.base_attr.alpha_lut.size;
		// ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		// memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		// tmp_sthattr.base_attr.beta_lut.offset = tmp_sthattr.base_attr.beta_lut.size;
		// tmp_sthattr.base_attr.blending->blending_mode = 2;
		// ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);

		//test invalid blending mode
		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.base_attr.blending->blending_mode = 4;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		tmp_sthattr.base_attr.blending->blending_mode = 6;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);

		//test invalid direct uven
		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.base_attr.blending->direct = 4;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.base_attr.blending->uv_en = 2;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);

		//test invalid src index
		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.base_attr.blending->src0_index = 5;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.base_attr.blending->src1_index = 4;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);

		//test invalid margin
		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.base_attr.blending->blending_mode = 0;
		tmp_sthattr.base_attr.blending->margin = 128;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		tmp_sthattr.base_attr.blending->margin = 0;
		tmp_sthattr.base_attr.blending->margin_inv = 0;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);

		//test invalid gain
		for (auto ch=0; ch<3; ch++) {
			memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
			tmp_sthattr.base_attr.blending->gain_src0_yuv[ch] = 2048;
			ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		}
		for (auto ch=0; ch<3; ch++) {
			memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
			tmp_sthattr.base_attr.blending->gain_src1_yuv[ch] = 2048;
			ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		}

		//test invalid h/w
		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.inch_attr[0].height = 3841;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		tmp_sthattr.inch_attr[0].height = 0;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);

		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.och_attr.width = 3841;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		tmp_sthattr.och_attr.width = 0;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);

		//test invalid stride
		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.inch_attr[0].strid[0] += 1;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.inch_attr[0].strid[0] -= 16;
		tmp_sthattr.inch_attr[0].strid[1] -= 16;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);

		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.och_attr.strid[0] += 1;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.och_attr.strid[0] -= 16;
		tmp_sthattr.och_attr.strid[1] -= 16;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);


		// normal test
		ASSERT_EQ(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &sthattr, outbufferY, outbufferUv), 0);

		//test invalid roix/y
		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.inch_attr[0].rois[0].roi_x = tmp_sthattr.inch_attr[0].width;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		tmp_sthattr.inch_attr[0].rois[0].roi_x = tmp_sthattr.inch_attr[0].width - tmp_sthattr.inch_attr[0].rois[0].roi_w;
		ASSERT_EQ(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		tmp_sthattr.inch_attr[0].rois[0].roi_x = tmp_sthattr.inch_attr[0].width - tmp_sthattr.inch_attr[0].rois[0].roi_w + 1;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);

		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.inch_attr[1].rois[0].roi_x = tmp_sthattr.inch_attr[1].width;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		tmp_sthattr.inch_attr[1].rois[0].roi_x = tmp_sthattr.inch_attr[1].width - tmp_sthattr.inch_attr[1].rois[0].roi_w;
		ASSERT_EQ(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		tmp_sthattr.inch_attr[1].rois[0].roi_x = tmp_sthattr.inch_attr[1].width - tmp_sthattr.inch_attr[1].rois[0].roi_w + 1;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);

		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.och_attr.rois[0].roi_x = tmp_sthattr.och_attr.width;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		tmp_sthattr.och_attr.rois[0].roi_x = tmp_sthattr.och_attr.width - tmp_sthattr.och_attr.rois[0].roi_w;
		ASSERT_EQ(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		tmp_sthattr.och_attr.rois[0].roi_x = tmp_sthattr.och_attr.width - tmp_sthattr.och_attr.rois[0].roi_w + 1;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);

		//test invalid roi w/h
		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.och_attr.rois[0].roi_w += 1;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		tmp_sthattr.inch_attr[0].rois[0].roi_h = 2001;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		tmp_sthattr.inch_attr[0].rois[0].roi_h = 0;
		ASSERT_LT(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);

		//normal test
		ASSERT_EQ(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &sthattr, outbufferY, outbufferUv), 0);

		//test normal two freams
		memcpy(tmp_inputbufferY, inputbufferY, sizeof(inputbufferY));
		memcpy(&tmp_sthattr, &sthattr, sizeof(sthAttr));
		tmp_sthattr.base_attr.roi_nums = 1;
		tmp_sthattr.base_attr.img_nums = 2;
		tmp_inputbufferY[2] = NULL;
		tmp_inputbufferY[3] = NULL;
		ASSERT_EQ(sthProcessImage(sth_handle, tmp_inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);
		//test invalid two freams
		memcpy(tmp_inputbufferY, inputbufferY, sizeof(inputbufferY));
		tmp_inputbufferY[0] = NULL;
		tmp_inputbufferY[1] = NULL;
		ASSERT_LT(sthProcessImage(sth_handle, tmp_inputbufferY, inputbufferUv, &tmp_sthattr, outbufferY, outbufferUv), 0);

		//normal test
		ASSERT_EQ(sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &sthattr, outbufferY, outbufferUv), 0);
		ASSERT_EQ(sthDeinit(sth_handle), 0);
	}
}