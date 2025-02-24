#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>

#include "gtest/gtest.h"
#include "hb_vin_data_info.h"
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

#ifdef ENABLE_DISPLAY
#include "idu_interface.h"
#endif

#ifdef ENABLE_HBPLAYER
#include "hb_tool_server.h"
tool_event_t *vpm_sth_event;
#endif
#define vio_test_pr_fmt(fmt) "[VIO TEST STH TC]:[%s][%d]" fmt, __func__, __LINE__

using namespace ::testing;

class VpmSthTest : public testing::Test {
    protected:
	virtual void SetUp()
	{
		std::cout << "SetUp VpmSthTest case" << std::endl;
		pthread_mutex_init(&sth_lock, NULL);
		dp_worker_init();
		m_pipeid = 0;
#ifdef ENABLE_HBPLAYER
		vpm_sth_event = hb_tool_start_transfer(0);
		hb_tool_event_setcb(vpm_sth_event, NULL, NULL, NULL, NULL, NULL);
#endif
		vpm_frame_check_init();
	}

	virtual void TearDown()
	{
		std::cout << "TearDown VpmSthTest case" << std::endl;
		pthread_mutex_destroy(&sth_lock);
		dp_worker_deinit();
#ifdef ENABLE_HBPLAYER
		hb_tool_stop_transfer(vpm_sth_event);
#endif
	}

    public:
	uint32_t m_pipeid;
	pthread_mutex_t sth_lock;
};


void stitch_memory_allocator(int32_t type, uint32_t w, uint32_t h, frame_t* frame)
{
	hbn_vnode_image_t img = {0};
	hb_mem_common_buf_t y_buf = {0};
	hb_mem_common_buf_t uv_buf = {0};

	if (type == 2) {
		alloc_com_buffer(&y_buf, w * h, 1);
		alloc_com_buffer(&uv_buf, w * h / 2, 1);
		frame->virt_y_addr = (char *)y_buf.virt_addr;
		frame->virt_uv_addr = (char *)uv_buf.virt_addr;

	} else if (type == 1) {
		alloc_graphic_buffer(&img, w, h, 1, MEM_PIX_FMT_NV12);
		frame->virt_y_addr = (char *)img.buffer.virt_addr[0];
		frame->virt_uv_addr = (char *)img.buffer.virt_addr[1];
	} else {
		alloc_com_buffer(&y_buf, w * h * 3 / 2, 1);
		frame->virt_y_addr = (char *)y_buf.virt_addr;
		frame->virt_uv_addr = (char *)y_buf.virt_addr + w * h;
	}
	frame->y_size = w * h;
	frame->uv_size = w * h / 2;
	frame->width = w;
	frame->height = h;
}

void stitch_memory_free(frame_t* frame)
{
	hb_mem_buffer_type_t type = HB_MEM_BUFFER_TYPE_MAX;
	hb_mem_graphic_buf_t buffer = {0};
	hb_mem_common_buf_t com_buf = {0};

	hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)frame->virt_y_addr, &type, NULL, &buffer);
	vio_gtest_info("buffer.fd[0] = %d, buffer.fd[1] = %d", buffer.fd[0], buffer.fd[1]);
	if (type == HB_MEM_BUFFER_TYPE_COMMON) {
		hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)frame->virt_uv_addr, &type, &com_buf, NULL);
		vio_gtest_info("buffer.fd[0] = %d, com_buf.fd = %d", buffer.fd[0], com_buf.fd);
		if (com_buf.fd != buffer.fd[0])
			hb_mem_free_buf(com_buf.fd);
	}
	if (buffer.fd[0] != 0) {
		hb_mem_free_buf(buffer.fd[0]);
	}
}


static pthread_mutex_t g_mutex;
void *sth_vapi_test_worker(void *arg)
{
	char name[64] = { 0 };
	int32_t i, ret = 0;
	stitch_resource_t *stitch_res = (stitch_resource_t *)arg;
	uint32_t roinum = stitch_res->roi_num;
	roi_cfg_t *roi_cfg = stitch_res->roi_cfg;
	lut_table_t *lut_table = &(stitch_res->lut_table);

	frame_t src_frame[4] = {0};
	frame_t dst_frame;
	sth_mode_ctrl_t mode_ctrl;
	mode_ctrl.working_mode = STITCH_MODE_EXTERNAL_BUF;
	mode_ctrl.obuf_num = 0;
	uint32_t frame_num = stitch_res->src_nums;
	hb_mem_common_buf_t alpha_buffer = {0};
	hb_mem_common_buf_t beta_buffer = {0};

	for (i = 0; i < (int32_t)stitch_res->src_nums; i++) {
		stitch_memory_allocator(rand()%3, stitch_res->src_w[i], stitch_res->src_h[i], &src_frame[i]);
		read_yuv420_file(stitch_res->test_image_file[i], src_frame[i].virt_y_addr,
						src_frame[i].virt_uv_addr, src_frame[i].y_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_frame[i].virt_y_addr, src_frame[i].y_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_frame[i].virt_uv_addr, src_frame[i].uv_size);

		src_frame[i].pic_id = 0;
		src_frame[i].buf_index = 0;
	}

	if (stitch_res->alpha_file_size != 0) {
		alloc_com_buffer(&alpha_buffer, stitch_res->alpha_file_size, 1);
		(void)load_file_2_buff(stitch_res->alpha_file, (char *)alpha_buffer.virt_addr, stitch_res->alpha_file_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)alpha_buffer.virt_addr, stitch_res->alpha_file_size);
		lut_table->alpha_lut_table.pa_lut = alpha_buffer.phys_addr;
		lut_table->alpha_lut_table.lut_parameter = (char *)alpha_buffer.virt_addr;
		lut_table->alpha_lut_table.size = stitch_res->alpha_file_size;
	}
	if (stitch_res->beta_file_size != 0) {
		alloc_com_buffer(&beta_buffer, stitch_res->beta_file_size, 1);
		(void)load_file_2_buff(stitch_res->beta_file, (char *)beta_buffer.virt_addr, stitch_res->beta_file_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)beta_buffer.virt_addr, stitch_res->beta_file_size);
		lut_table->beta_lut_table.pa_lut = beta_buffer.phys_addr;
		lut_table->beta_lut_table.lut_parameter = (char *)beta_buffer.virt_addr;
		lut_table->beta_lut_table.size = stitch_res->beta_file_size;
	}

	i = 0;
	while (stitch_res->ctx.work_info.running != 0) {
		stitch_memory_allocator(rand()%3, stitch_res->out_w, stitch_res->out_h, &dst_frame);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_frame.virt_y_addr, dst_frame.y_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_frame.virt_uv_addr, dst_frame.uv_size);
		pthread_mutex_lock(&g_mutex);
		ret = hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, lut_table, NULL);
		if (ret < 0) {
			stitch_res->ctx.error[0] += 1;
			printf("set_cfg error: ret = %d\n", ret);
		} else {
			ret = hb_videostitch_blending_process(frame_num, src_frame, &dst_frame);
			if (ret < 0) {
				stitch_res->ctx.error[0] += 1;
				printf("process error: ret = %d\n", ret);
			}
		}
		pthread_mutex_unlock(&g_mutex);
		hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_frame.virt_y_addr, dst_frame.y_size);
		hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_frame.virt_uv_addr, dst_frame.uv_size);
		sprintf(name, "thread%lu_dst_w%d_h%d_cnt%d.yuv", pthread_self(), stitch_res->out_w, stitch_res->out_h,
			i);
		if (stitch_res->ctx.need_dump) {
			dumpToFile2plane(name, (char *)(dst_frame.virt_y_addr),
					 (char *)(dst_frame.virt_uv_addr), dst_frame.y_size,
					 dst_frame.uv_size);
		}
		stitch_memory_free(&dst_frame);
		i++;
	}
	return NULL;
}

TEST_F(VpmSthTest, vpf_sth_vapi_muti_thread_test)
{
	uint32_t index = 0;
	std::string cfgs_string(stitch_cfg);
	std::string::size_type start = 0;
	std::string::size_type end = 0;
	stitch_resource_t mut_stitch_res[16]; //最多线程数

	ASSERT_EQ(hb_videostitch_init(), 0);
	pthread_mutex_init(&g_mutex, NULL);
	while (end != std::string::npos) { //遍历文件路径josn通过';'分隔，支持解析多个配置文件，开启多线程
		end = cfgs_string.find(';', start);
		std::cout << cfgs_string.substr(start, end - start) << std::endl;
		std::string cfg_path = cfgs_string.substr(start, end - start);
		start = end + 1;
		memset(&mut_stitch_res[index], 0, sizeof(stitch_resource_t));
		mut_stitch_res[index].ctx.run_time = 10;
		mut_stitch_res[index].ctx.need_dump = 0;
		mut_stitch_res[index].ctx.work_info.running = 1;
		context_info_check(&mut_stitch_res[index].ctx);
		ASSERT_EQ(stitch_cfg_parser(cfg_path.c_str(), &mut_stitch_res[index]), 0);
		pthread_create(&mut_stitch_res[index].ctx.work_info.thid, NULL, sth_vapi_test_worker,
			       (void *)(&mut_stitch_res[index]));
		index++;
	}
	sleep(mut_stitch_res[0].ctx.run_time);
	for (int i = 0; i < index; i++) {
		mut_stitch_res[i].ctx.work_info.running = 0;
		vio_gtest_info("Test sth_vapi_test_worker thread%lu---try stop.\n",
			       mut_stitch_res[i].ctx.work_info.thid);
		pthread_join(mut_stitch_res[i].ctx.work_info.thid, NULL);
		ASSERT_EQ(mut_stitch_res[i].ctx.error[0], 0);
	}
	ASSERT_EQ(hb_videostitch_deinit(), 0);
	pthread_mutex_destroy(&g_mutex);
}

TEST_F(VpmSthTest, vpf_sth_vapi_test)
{
	stitch_resource_t stitch_res;
	int32_t i;
	char name[64] = { 0 };
	hbn_vnode_image_t dst_img;
	// hb_mem_common_buf_t dst_img;
	hbn_vnode_image_t src_img[4];
	bool performance_test = false, update_buf = true;
	const char *value = getenv("ENV_STITCH_PERFORMANCE_TEST");
	if (value != NULL) {
		printf("=== stitch performance test ===\n");
		performance_test = true;
	}

	memset(&stitch_res, 0, sizeof(stitch_resource_t));
	stitch_res.ctx.run_time = 10;
	stitch_res.ctx.need_dump = 0;
	stitch_res.ctx.need_gdc_process = -1;
	stitch_res.ctx.need_pym_process = 0;
	stitch_res.ctx.work_info.pipe_id = pipe_id;
	stitch_res.ctx.work_info.data_type = HB_VIO_PYM_DATA_V3;
	stitch_res.ctx.work_info.running = 1;
	// stitch_res.ctx.gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	context_info_check(&stitch_res.ctx);

	vio_gtest_dbg("Test Stitch cfg is %s \n", stitch_cfg);

	ASSERT_EQ(stitch_cfg_parser(stitch_cfg, &stitch_res), 0);
	uint32_t roinum = stitch_res.roi_num;
	roi_cfg_t *roi_cfg = stitch_res.roi_cfg;
	cgp_addr_t *cgp_addr = &(stitch_res.cgp_addr);
	lut_table_t *lut_table = &(stitch_res.lut_table);
	frameinfo_t *frameinfo = &(stitch_res.src_img);
	frame_t dst_frame;
	frameinfo->frame_num = stitch_res.src_nums;
	hb_mem_common_buf_t alpha_buffer = {0};
	hb_mem_common_buf_t beta_buffer = {0};

	for (i = 0; i < (int32_t)stitch_res.src_nums; i++) {
		alloc_graphic_buffer(&src_img[i], stitch_res.src_w[i], stitch_res.src_h[i], 1, MEM_PIX_FMT_NV12);
		read_yuv420_file(stitch_res.test_image_file[i], (char *)src_img[i].buffer.virt_addr[0],
				 (char *)src_img[i].buffer.virt_addr[1], src_img[i].buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[0], src_img[i].buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[1], src_img[i].buffer.size[1]);
		vio_gtest_info("frame[%d]vaddr0=%llx ,paddr0=%llx \n", i, (uintptr_t)(src_img[i].buffer.virt_addr[0]),
			       src_img[i].buffer.phys_addr[0]);
		vio_gtest_info("frame[%d]vaddr1=%llx ,paddr1=%llx \n", i, (uintptr_t)(src_img[i].buffer.virt_addr[1]),
			       src_img[i].buffer.phys_addr[1]);
		frameinfo->frame[i].buf_index = 0;
		frameinfo->frame[i].pic_id = 0;
		frameinfo->frame[i].virt_y_addr = (char *)src_img[i].buffer.virt_addr[0];
		frameinfo->frame[i].virt_uv_addr = (char *)src_img[i].buffer.virt_addr[1];
	}

	if (stitch_res.alpha_file_size != 0) {
		alloc_com_buffer(&alpha_buffer, stitch_res.alpha_file_size, 1);
		printf("alpha_buffer.share_id = %d\n", alpha_buffer.share_id);
		load_file_2_buff(stitch_res.alpha_file, (char *)alpha_buffer.virt_addr, stitch_res.alpha_file_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)alpha_buffer.virt_addr, stitch_res.alpha_file_size);
		lut_table->alpha_lut_table.lut_parameter = (char *)alpha_buffer.virt_addr;
		lut_table->alpha_lut_table.pa_lut = alpha_buffer.phys_addr;
		lut_table->alpha_lut_table.size = stitch_res.alpha_file_size;
	}
	if (stitch_res.beta_file_size != 0) {
		alloc_com_buffer(&beta_buffer, stitch_res.beta_file_size, 1);
		printf("beta_buffer.share_id = %d\n", alpha_buffer.share_id);
		load_file_2_buff(stitch_res.beta_file, (char *)beta_buffer.virt_addr, stitch_res.beta_file_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)beta_buffer.virt_addr, stitch_res.beta_file_size);
		lut_table->beta_lut_table.lut_parameter = (char *)beta_buffer.virt_addr;
		lut_table->beta_lut_table.pa_lut = beta_buffer.phys_addr;
		lut_table->beta_lut_table.size = stitch_res.beta_file_size;
	}
	sth_mode_ctrl_t mode_ctrl;
	mode_ctrl.working_mode = STITCH_MODE_EXTERNAL_BUF;
	mode_ctrl.obuf_num = 0;
	ASSERT_EQ(hb_videostitch_init(), 0);
	ASSERT_EQ(hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, lut_table, NULL), 0);
	for (i = 0; i < stitch_res.ctx.loop_cnt; i++) {
		if (update_buf == true) {
			alloc_graphic_buffer(&dst_img, stitch_res.out_w, stitch_res.out_h, 1, MEM_PIX_FMT_NV12);
			hb_mem_flush_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[0], dst_img.buffer.size[0]);
			hb_mem_flush_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[1], dst_img.buffer.size[1]);
			dst_frame.buf_index = 0;
			dst_frame.virt_y_addr = (char *)dst_img.buffer.virt_addr[0];
			dst_frame.virt_uv_addr = (char *)dst_img.buffer.virt_addr[1];
			if (performance_test == true) {
				update_buf = false;
			}
		}

		ASSERT_EQ(hb_videostitch_blending_process(frameinfo->frame_num, frameinfo->frame, &dst_frame), 0);

		if (performance_test == false) {
			// ASSERT_EQ(hb_videostitch_process(roinum, roi_cfg, frameinfo, &result_addr, cgp_addr, lut_table), 0);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[0], dst_img.buffer.size[0]);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[1], dst_img.buffer.size[1]);
			sprintf(name, "dst_w%d_h%d_cnt%d.yuv", stitch_res.out_w, stitch_res.out_h, i);
			if (stitch_res.ctx.need_dump)
				dumpToFile2plane(name, (char *)(dst_img.buffer.virt_addr[0]),
						(char *)(dst_img.buffer.virt_addr[1]), dst_img.buffer.size[0],
						dst_img.buffer.size[1]);
			if (stitch_res.ctx.md5_str != NULL) {
				uint8_t md5_value[MD5_LEN];
				memset(md5_value, 0, MD5_LEN);
				vnode_imge_md5_sum(&dst_img, md5_value);
				char hash_str[MD5_LEN * 2 + 2];
				format_hash(md5_value, hash_str, sizeof(hash_str));
				ASSERT_EQ(strcmp(hash_str, stitch_res.ctx.md5_str), 0);
				vio_gtest_dbg("hash_str = %s, md5_value = %s\n", hash_str, stitch_res.ctx.md5_str);
			}
			hb_mem_free_buf(dst_img.buffer.fd[0]);
		}
	}
	ASSERT_EQ(hb_videostitch_deinit(), 0);
}

TEST_F(VpmSthTest, vpf_sth_vapi_test_with_internal_obuf)
{
	stitch_resource_t stitch_res;
	int32_t i;
	char name[64] = { 0 };
	hbn_vnode_image_t src_img[4];

	memset(&stitch_res, 0, sizeof(stitch_resource_t));
	stitch_res.ctx.run_time = 10;
	stitch_res.ctx.need_dump = 0;
	stitch_res.ctx.need_gdc_process = -1;
	stitch_res.ctx.need_pym_process = 0;
	stitch_res.ctx.work_info.pipe_id = pipe_id;
	stitch_res.ctx.work_info.data_type = HB_VIO_PYM_DATA_V3;
	stitch_res.ctx.work_info.running = 1;
	context_info_check(&stitch_res.ctx);

	vio_gtest_dbg("Test Stitch cfg is %s \n", stitch_cfg);

	ASSERT_EQ(stitch_cfg_parser(stitch_cfg, &stitch_res), 0);
	uint32_t roinum = stitch_res.roi_num;
	roi_cfg_t *roi_cfg = stitch_res.roi_cfg;
	cgp_addr_t *cgp_addr = &(stitch_res.cgp_addr);
	lut_table_t *lut_table = &(stitch_res.lut_table);
	frameinfo_t *frameinfo = &(stitch_res.src_img);
	frame_t dst_frame;
	frameinfo->frame_num = stitch_res.src_nums;
	hb_mem_common_buf_t alpha_buffer = {0};
	hb_mem_common_buf_t beta_buffer = {0};

	for (i = 0; i < (int32_t)stitch_res.src_nums; i++) {
		alloc_graphic_buffer(&src_img[i], stitch_res.src_w[i], stitch_res.src_h[i], 1, MEM_PIX_FMT_NV12);
		read_yuv420_file(stitch_res.test_image_file[i], (char *)src_img[i].buffer.virt_addr[0],
				 (char *)src_img[i].buffer.virt_addr[1], src_img[i].buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[0], src_img[i].buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[1], src_img[i].buffer.size[1]);
		vio_gtest_info("frame[%d]vaddr0=%llx ,paddr0=%llx \n", i, (uintptr_t)(src_img[i].buffer.virt_addr[0]),
			       src_img[i].buffer.phys_addr[0]);
		vio_gtest_info("frame[%d]vaddr1=%llx ,paddr1=%llx \n", i, (uintptr_t)(src_img[i].buffer.virt_addr[1]),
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
	sth_mode_ctrl_t mode_ctrl;
	mode_ctrl.working_mode = STITCH_MODE_INTERNAL_BUF;
	mode_ctrl.obuf_num = 8;
	ASSERT_EQ(hb_videostitch_init(), 0);
	ASSERT_EQ(hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, lut_table, NULL), 0);
	for (i = 0; i < stitch_res.ctx.loop_cnt; i++) {
		memset(&dst_frame, 0, sizeof(frame_t));
		ASSERT_EQ(hb_videostitch_blending_process(frameinfo->frame_num, frameinfo->frame, &dst_frame), 0);
		hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_frame.virt_y_addr, dst_frame.y_size);
		hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_frame.virt_uv_addr, dst_frame.uv_size);
		sprintf(name, "dst_w%d_h%d_cnt%d.yuv", stitch_res.out_w, stitch_res.out_h, i);
		if (stitch_res.ctx.need_dump)
			dumpToFile2plane(name, dst_frame.virt_y_addr, dst_frame.virt_uv_addr, dst_frame.y_size,
					 dst_frame.uv_size);
		ASSERT_EQ(hb_videostitch_releaseframe(&dst_frame), 0);
	}
	ASSERT_EQ(hb_videostitch_deinit(), 0);
}

TEST_F(VpmSthTest, vpf_sth_hbn_test)
{
	vio_gtest_info("------- Test case VpmPymTest vpf_sth_feedback_test -----\n");
	uint32_t pipe_id = m_pipeid;
	char name[64] = { 0 };

	stitch_resource_t stitch_res;
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX];
	int32_t vnode_fd;
	hbn_vnode_image_t src_img[4] = { 0 };

	hbn_vnode_image_t out_img;
	int32_t i;
	int32_t loop;
	hb_mem_common_buf_t alpha_buffer = {0};
	hb_mem_common_buf_t beta_buffer = {0};

	vpm_test_context ctx;

	memset(&ctx, 0x0, sizeof(vpm_test_context));
	ctx.run_time = 10;
	ctx.need_dump = 0;
	ctx.need_gdc_process = -1;
	ctx.need_pym_process = 0;
	ctx.work_info.pipe_id = pipe_id;
	ctx.work_info.data_type = HB_VIO_PYM_DATA_V3;
	ctx.work_info.running = 1;

	context_info_check(&ctx);
	ASSERT_EQ(stitch_cfg_parser(stitch_cfg, &stitch_res), 0);

	for (loop = 0; loop < 2; loop++) {
		ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
		vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_STITCH, 0);
		ASSERT_GT(vnode_fd, 0);

		for (i = 0; i < (int32_t)stitch_res.src_nums; i++) {
			alloc_graphic_buffer(&src_img[i], stitch_res.src_w[i], stitch_res.src_h[i], 1,
					     MEM_PIX_FMT_NV12);
			read_yuv420_file(stitch_res.test_image_file[i], (char *)src_img[i].buffer.virt_addr[0],
					 (char *)src_img[i].buffer.virt_addr[1], src_img[i].buffer.size[0]);
			hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[0],
						    src_img[i].buffer.size[0]);
			hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[1],
						    src_img[i].buffer.size[1]);
		}

		if (stitch_res.alpha_file_size != 0) {
			alloc_com_buffer(&alpha_buffer, stitch_res.alpha_file_size, 1);
			(void)load_file_2_buff(stitch_res.alpha_file, (char *)alpha_buffer.virt_addr,
					 stitch_res.alpha_file_size);
			hb_mem_flush_buf_with_vaddr((uint64_t)alpha_buffer.virt_addr, stitch_res.alpha_file_size);
		}
		if (stitch_res.beta_file_size != 0) {
			alloc_com_buffer(&beta_buffer, stitch_res.beta_file_size, 1);
			(void)load_file_2_buff(stitch_res.beta_file, (char *)beta_buffer.virt_addr,
					 stitch_res.beta_file_size);
			hb_mem_flush_buf_with_vaddr((uint64_t)beta_buffer.virt_addr, stitch_res.beta_file_size);
		}

		ASSERT_EQ(hbn_vflow_start(vflow_fd[0]), 0);
		struct stitch_base_attr base_attr;
		ASSERT_EQ(hbn_vnode_get_attr(vnode_fd, &base_attr), 0);
		base_attr.alpha_lut.share_id = alpha_buffer.share_id;
		base_attr.alpha_lut.size = stitch_res.alpha_file_size;
		base_attr.beta_lut.share_id = beta_buffer.share_id;
		base_attr.beta_lut.size = stitch_res.beta_file_size;
		ASSERT_EQ(hbn_vnode_set_attr_ex(vnode_fd, &base_attr), 0);

		for (i = 0; i < ctx.loop_cnt; i++) {
			if (ctx.vio_start_stop) {
				ASSERT_EQ(hbn_vflow_stop(vflow_fd[0]), 0);
				ASSERT_EQ(hbn_vflow_start(vflow_fd[0]), 0);
			}
			ASSERT_EQ(hbn_vnode_sendframe_async(vnode_fd, 3, &src_img[3]), 0);
			ASSERT_EQ(hbn_vnode_sendframe_async(vnode_fd, 2, &src_img[2]), 0);
			ASSERT_EQ(hbn_vnode_sendframe_async(vnode_fd, 1, &src_img[1]), 0);
			ASSERT_EQ(hbn_vnode_sendframe(vnode_fd, 0, &src_img[0]), 0);
			ASSERT_EQ(hbn_vnode_getframe(vnode_fd, 0, 1000, &out_img), 0);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buffer.virt_addr[0], out_img.buffer.size[0]);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buffer.virt_addr[1], out_img.buffer.size[1]);
			sprintf(name, "dst_w%d_h%d_cnt%d.yuv", out_img.buffer.width, out_img.buffer.height, i);
			if (ctx.need_dump)
				dumpToFile2plane(name, (char *)(out_img.buffer.virt_addr[0]),
						 (char *)(out_img.buffer.virt_addr[1]), out_img.buffer.size[0],
						 out_img.buffer.size[1]);
			ASSERT_EQ(hbn_vnode_releaseframe(vnode_fd, 0, &out_img), 0);
		}
		ASSERT_EQ(hbn_vflow_stop(vflow_fd[0]), 0);
		hbn_vflow_destroy(vflow_fd[0]);

		for (i = 0; i < (int32_t)stitch_res.src_nums; i++) {
			hb_mem_free_buf(src_img[i].buffer.fd[0]);
		}
	}
	vpm_hb_mem_deinit();
	ctx.run_time--;
}

void *sth_feedback_worker(void *arg)
{
	int32_t ret;
	hbn_vnode_image_t out_img;
	char name[64] = { 0 };
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;
	uint32_t cnt = 0;
	uint32_t sync_status = 0;

	vio_gtest_dbg("pipe(%u)Test(%s)sth_worker Ready !\n", info->pipe_id, buf_name[info->data_type]);

	// while (info->running) {
	for (cnt = 0; cnt < context->loop_cnt; cnt++) {
		ret = hbn_vnode_getframe(info->priv_fd, 0, 1000, &out_img);
		sync_status = (out_img.info.frame_done & 0xff00) >> 8; //获取驱动同步状态
		vio_gtest_info("sth_worker, ret = %d\n", ret);
		if (ret == 0) {
			cnt++;
			sprintf(name, "dst_w%d_h%d_cnt%d_sync_status%d.yuv", out_img.buffer.width,
				out_img.buffer.height, cnt, sync_status);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buffer.virt_addr[0], out_img.buffer.size[0]);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buffer.virt_addr[1], out_img.buffer.size[1]);
			if (context->need_dump)
				dumpToFile2plane(name, (char *)(out_img.buffer.virt_addr[0]),
						 (char *)(out_img.buffer.virt_addr[1]), out_img.buffer.size[0],
						 out_img.buffer.size[1]);
			hbn_vnode_releaseframe(info->priv_fd, 0, &out_img);
		} else {
			context->error[info->data_type]++;
			vio_gtest_info("hbn_vnode_getframe fail, ret = %d\n", ret);
		}
		usleep(TEST_SLEEP_TIME);
	}
	vio_gtest_dbg("pipe(%u)Test(%s)sth_worker quit !\n", info->pipe_id, buf_name[info->data_type]);
	info->running = 0;
	return NULL;
}

TEST_F(VpmSthTest, vpf_gdc_bind_sth_test)
{
	vio_gtest_info("------- Test case VpmPymTest vpf_gdc_bind_sth test -----\n");
	uint32_t pipe_id = m_pipeid;
	int32_t vnode_fd;
	int32_t sth_fd;
	int32_t i, j, cnt = 0;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	struct timeval time_now;

	hbn_vnode_image_t src_img[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hb_mem_common_buf_t config_bin[HBN_VFLOW_PIPELINE_MAX] = {0};
	gdc_settings_t gdc_setting = {0};
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0};
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX];
	bool abnormal = false;
	uint32_t rand_val = 0;
	srand((unsigned)time(NULL));

	const char *value = getenv("ENV_STITCH_ABNORMAL_TEST");
	if (value != NULL) {
		abnormal = true;
	}

	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 10;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = pipe_id;
		TestContext[i].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[i].work_info.running = 1;
		TestContext[i].gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
		context_info_check(&TestContext[i]);
	}

	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);
	//初始化GDC
	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] != 0) {
			gdc_cfg_bin_gen(TestContext[i].gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
			alloc_com_buffer(&config_bin[i], config_size, 1);
			memcpy(config_bin[i].virt_addr, cfg_buf, config_size);
			hb_mem_flush_buf_with_vaddr((uint64_t)config_bin[i].virt_addr, config_size);
			for (j = 0; j < 16; j++) {
				vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_GDC, j);
				if (vnode_fd > 0)
					break;
			}
			hbn_vflow_start(vflow_fd[i]);
			hbn_vnode_get_attr(vnode_fd, &gdc_setting);
			gdc_setting.gdc_config.config_addr = config_bin[i].phys_addr;
			gdc_setting.gdc_config.config_size = config_bin[i].size;
			gdc_setting.binary_ion_id = config_bin[i].share_id;
			gdc_setting.binary_offset = config_bin[i].offset;
			hbn_vnode_set_attr_ex(vnode_fd, &gdc_setting);
		}
	}
	//准备gdc buf
	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		alloc_graphic_buffer(&src_img[i], gdc_setting.gdc_config.input_stride,
				     gdc_setting.gdc_config.input_height, 1, MEM_PIX_FMT_NV12);
		read_yuv420_file(TestContext[0].gdc_src_pic, (char *)(src_img[i].buffer.virt_addr[0]),
				 (char *)(src_img[i].buffer.virt_addr[1]), src_img[i].buffer.size[0]);

		hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[0], src_img[i].buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[1], src_img[i].buffer.size[1]);
	}

	sth_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_STITCH, 0);
	TestContext[0].work_info.priv_fd = sth_fd;
	pthread_create(&TestContext[0].work_info.thid, NULL, sth_feedback_worker, (void *)(&TestContext[0]));

	// for (cnt = 0; cnt < TestContext[0].loop_cnt && ; cnt++) {
	while (TestContext[0].work_info.running) {
		gettimeofday(&time_now, NULL);
		for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
			if (vflow_fd[i] != 0) {
				src_img[i].info.timestamps = cnt * 33000;
				src_img[i].info.bufferindex = cnt % 8;
				src_img[i].info.frame_id = cnt;
				src_img[i].info.tv.tv_sec = time_now.tv_sec;
				src_img[i].info.tv.tv_usec = time_now.tv_usec;
				for (j = 0; j < 16; j++) {
					vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_GDC, j);
					if (vnode_fd > 0)
						break;
				}
				if (abnormal)
					rand_val = rand() % 20;

				if (rand_val == 3 && cnt > 2) { // 构造N-X帧
					src_img[i].info.frame_id = (cnt - 2);
					src_img[i].info.timestamps = (cnt - 2) * 33;
					ASSERT_EQ(hbn_vnode_sendframe(vnode_fd, 0, &src_img[i]), 0);
					printf("S[%d]N-2, frame id %d \n", i, cnt);
					continue;
				}
				if (rand_val == 7 && i > 0) { //构造重复帧
					ASSERT_EQ(hbn_vnode_sendframe(vnode_fd, 0, &src_img[i]), 0);
					for (j = 0; j < 16; j++) {
						vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[i - 1], HB_GDC, j);
						if (vnode_fd > 0)
							break;
					}
					ASSERT_EQ(hbn_vnode_sendframe(vnode_fd, 0, &src_img[i]), 0);
					src_img[i].info.timestamps = cnt * 33 + rand() % 7;
					src_img[i].info.bufferindex = cnt % 8 + 8;
					printf("S[%d]repeat frame, frame id %d \n", i - 1, cnt);
					continue;
				}
				if (rand_val == 5) {
					printf("S[%d]drop frame, frame id %d \n", i, cnt);
				} else {
					ASSERT_EQ(hbn_vnode_sendframe(vnode_fd, 0, &src_img[i]), 0);
				}
			}
		}
		usleep(TEST_SLEEP_TIME * 10);
		cnt += 1;
	}

	ASSERT_EQ(TestContext[0].error[TestContext[0].work_info.data_type], 0);
	vio_gtest_info("pipe(%d)Test STH feedback work thread%lu---try stop.\n", pipe_id,
		       TestContext[0].work_info.thid);
	pthread_join(TestContext[0].work_info.thid, NULL);
	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) { //底层bind，需要将stop和 destroy分开 否则会导致措辞stop 报错
		if (vflow_fd[i] != 0) {
			hbn_vflow_stop(vflow_fd[i]);
		}
	}
	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] != 0) {
			hbn_vflow_destroy(vflow_fd[i]);
			hb_mem_free_buf(config_bin[i].fd);
		}
	}
	vpm_hb_mem_deinit();
}

#define FLOW_NUMS 4
TEST_F(VpmSthTest, vpf_gdc_bind_sth_apa)
{
	vio_gtest_info("------- Test case VpmPymTest vpf_gdc_bind_sth test -----\n");
	uint32_t pipe_id = m_pipeid;
	int32_t vnode_fd;
	int32_t sth_fd;
	int32_t i, j, cnt;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	char name[64] = { 0 };
	struct timeval time_now;

	hbn_vnode_image_t src_img[FLOW_NUMS] = { 0 };
	hb_mem_common_buf_t config_bin[FLOW_NUMS] = {0};
	gdc_settings_t gdc_setting = {0};
	hbn_vflow_handle_t vflow_fd[FLOW_NUMS] = { 0 };
	vpm_test_context TestContext[FLOW_NUMS];
	stitch_resource_t stitch_res;
	hb_mem_common_buf_t alpha_buffer = {0};
	hb_mem_common_buf_t beta_buffer = {0};

	for (i = 0; i < FLOW_NUMS; i++) {
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 10;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = pipe_id;
		TestContext[i].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[i].work_info.running = 1;
		context_info_check(&TestContext[i]);
	}
	const char *gdc_cfgs_path[FLOW_NUMS] = {
		"/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_gdc_bind_stitch_apa/camera_0_gdc_layout.json",
		"/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_gdc_bind_stitch_apa/camera_1_gdc_layout.json",
		"/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_gdc_bind_stitch_apa/camera_2_gdc_layout.json",
		"/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_gdc_bind_stitch_apa/camera_3_gdc_layout.json"
	};
	const char *gdc_src_img_path[FLOW_NUMS] = { "/app/testcase/S09_VPS/testsuite/res/stitch/camera_0.yuv",
						    "/app/testcase/S09_VPS/testsuite/res/stitch/camera_1.yuv",
						    "/app/testcase/S09_VPS/testsuite/res/stitch/camera_2.yuv",
						    "/app/testcase/S09_VPS/testsuite/res/stitch/camera_3.yuv" };
	ASSERT_EQ(stitch_cfg_parser(stitch_cfg, &stitch_res), 0);
	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	//初始化GDC
	for (i = 0; i < FLOW_NUMS; i++) {
		if (vflow_fd[i] != 0) {
			sprintf(name, "gdc_cfg_index%d.bin", i);
			gdc_cfg_bin_gen(gdc_cfgs_path[i], name, (void **)&cfg_buf, &config_size);
			alloc_com_buffer(&config_bin[i], config_size, 1);
			memcpy(config_bin[i].virt_addr, cfg_buf, config_size);
			hbn_free_gdc_cfg(cfg_buf);
			cfg_buf = NULL;
			hb_mem_flush_buf_with_vaddr((uint64_t)config_bin[i].virt_addr, config_size);
			for (j = 0; j < 16; j++) {
				vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_GDC, j);
				if (vnode_fd > 0)
					break;
			}
			hbn_vflow_start(vflow_fd[i]);
			hbn_vnode_get_attr(vnode_fd, &gdc_setting);
			gdc_setting.gdc_config.config_addr = config_bin[i].phys_addr;
			gdc_setting.gdc_config.config_size = config_bin[i].size;
			gdc_setting.binary_ion_id = config_bin[i].share_id;
			gdc_setting.binary_offset = config_bin[i].offset;
			hbn_vnode_set_attr_ex(vnode_fd, &gdc_setting);
		}
	}
	//准备gdc buf
	for (i = 0; i < FLOW_NUMS; i++) {
		alloc_graphic_buffer(&src_img[i], gdc_setting.gdc_config.input_stride,
				     gdc_setting.gdc_config.input_height, 1, MEM_PIX_FMT_NV12);
		read_yuv420_file(gdc_src_img_path[i], (char *)(src_img[i].buffer.virt_addr[0]),
				 (char *)(src_img[i].buffer.virt_addr[1]), src_img[i].buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[0], src_img[i].buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[1], src_img[i].buffer.size[1]);
	}

	if (stitch_res.alpha_file_size != 0) {
		alloc_com_buffer(&alpha_buffer, stitch_res.alpha_file_size, 1);
		(void)load_file_2_buff(stitch_res.alpha_file, (char *)alpha_buffer.virt_addr, stitch_res.alpha_file_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)alpha_buffer.virt_addr, stitch_res.alpha_file_size);
	}
	if (stitch_res.beta_file_size != 0) {
		alloc_com_buffer(&beta_buffer, stitch_res.beta_file_size, 1);
		(void)load_file_2_buff(stitch_res.beta_file, (char *)beta_buffer.virt_addr, stitch_res.beta_file_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)beta_buffer.virt_addr, stitch_res.beta_file_size);
	}
	sth_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_STITCH, 0);
	struct stitch_base_attr base_attr;
	ASSERT_EQ(hbn_vnode_get_attr(sth_fd, &base_attr), 0);
	base_attr.alpha_lut.share_id = alpha_buffer.share_id;
	base_attr.alpha_lut.size = stitch_res.alpha_file_size;
	base_attr.beta_lut.share_id = beta_buffer.share_id;
	base_attr.beta_lut.size = stitch_res.beta_file_size;
	ASSERT_EQ(hbn_vnode_set_attr_ex(sth_fd, &base_attr), 0);
	TestContext[0].work_info.priv_fd = sth_fd;
	pthread_create(&TestContext[0].work_info.thid, NULL, sth_feedback_worker, (void *)(&TestContext[0]));

	for (cnt = 0; cnt < TestContext[0].loop_cnt; cnt++) {
		gettimeofday(&time_now, NULL);
		for (i = 0; i < FLOW_NUMS; i++) {
			if (vflow_fd[i] != 0) {
				src_img[i].info.timestamps = cnt * 33;
				src_img[i].info.bufferindex = cnt % 8;
				src_img[i].info.frame_id = cnt;
				src_img[i].info.tv.tv_sec = time_now.tv_sec;
				src_img[i].info.tv.tv_usec = time_now.tv_usec;
				for (j = 0; j < 16; j++) {
					vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_GDC, j);
					if (vnode_fd > 0)
						break;
				}
				ASSERT_EQ(hbn_vnode_sendframe(vnode_fd, 0, &src_img[i]), 0);
#if 0
				sprintf(name, "src_w%d_h%d_index%d.yuv", src_img[i].buffer.width, src_img[i].buffer.height, i);
				if (TestContext[0].need_dump)
					dumpToFile2plane(name, (char *)(src_img[i].buffer.virt_addr[0]),
							(char *)(src_img[i].buffer.virt_addr[1]), src_img[i].buffer.size[0],
							src_img[i].buffer.size[1]);
				ret = hbn_vnode_getframe(vnode_fd, 0, 1000, &out_img);

				if (ret == 0) {
					sprintf(name, "dst_w%d_h%d_cnt%dindex%d.yuv", out_img.buffer.width, out_img.buffer.height, cnt, i);
					hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buffer.virt_addr[0], out_img.buffer.size[0]);
					hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buffer.virt_addr[1], out_img.buffer.size[1]);
					if (TestContext[0].need_dump)
						dumpToFile2plane(name, (char *)(out_img.buffer.virt_addr[0]),
								(char *)(out_img.buffer.virt_addr[1]), out_img.buffer.size[0],
								out_img.buffer.size[1]);
					hbn_vnode_releaseframe(vnode_fd, 0, &out_img);
				}
#endif
			}
		}
		usleep(33 * 1000);
	}
	TestContext[0].work_info.running = 0;
	ASSERT_EQ(TestContext[0].error[TestContext[0].work_info.data_type], 0);
	vio_gtest_info("pipe(%d)Test STH feedback work thread%lu---try stop.\n", pipe_id,
		       TestContext[0].work_info.thid);
	// pthread_join(TestContext[0].work_info.thid, NULL);
	for (i = 0; i < FLOW_NUMS; i++) {
		if (vflow_fd[i] != 0) {
			hbn_vflow_stop(vflow_fd[i]);
		}
	}
	for (i = 0; i < FLOW_NUMS; i++) {
		if (vflow_fd[i] != 0) {
			hbn_vflow_destroy(vflow_fd[i]);
			hb_mem_free_buf(config_bin[i].fd);
		}
	}
	vpm_hb_mem_deinit();
}

void *sth_data_reader_worker(void *arg)
{
	int32_t ret;
	hbn_vnode_image_t out_img;
	char name[64] = { 0 };
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;
	uint32_t cnt = 0;

	vio_gtest_dbg("pipe(%u)Test(%s)sth_worker Ready !\n", info->pipe_id, buf_name[info->data_type]);

	while (info->running) {
		// for (cnt = 0; cnt < context->loop_cnt; cnt++) {
		ret = hbn_vnode_getframe(info->priv_fd, 0, 1000, &out_img);
		vio_gtest_info("sth_worker, ret = %d\n", ret);
		if (ret == 0) {
			cnt++;
			sprintf(name, "dst_w%d_h%d_cnt%d.yuv", out_img.buffer.width, out_img.buffer.height, cnt);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buffer.virt_addr[0], out_img.buffer.size[0]);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buffer.virt_addr[1], out_img.buffer.size[1]);
			if (context->need_dump)
				dumpToFile2plane(name, (char *)(out_img.buffer.virt_addr[0]),
						 (char *)(out_img.buffer.virt_addr[1]), out_img.buffer.size[0],
						 out_img.buffer.size[1]);
			hbn_vnode_releaseframe(info->priv_fd, 0, &out_img);
		} else {
			context->error[info->data_type]++;
			vio_gtest_info("hbn_vnode_getframe fail, ret = %d\n", ret);
		}
	}
	vio_gtest_dbg("pipe(%u)Test(%s)sth_worker quit !\n", info->pipe_id, buf_name[info->data_type]);
	info->running = 0;
	return NULL;
}

TEST_F(VpmSthTest, vpf_scenario_bind_sth)
{
	vio_gtest_info("------- Test case VpmPymTest vpf_gdc_bind_sth test -----\n");
	uint32_t pipe_id = m_pipeid;
	int32_t vnode_fd;
	int32_t sth_fd;
	int32_t i, j, cnt;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	char name[64] = { 0 };
	struct timeval time_now;

	hbn_vnode_image_t src_img[FLOW_NUMS] = { 0 };
	hb_mem_common_buf_t config_bin[FLOW_NUMS] = {0};
	gdc_settings_t gdc_setting;
	hbn_vflow_handle_t vflow_fd[FLOW_NUMS] = { 0 };
	vpm_test_context TestContext[FLOW_NUMS];
	stitch_resource_t stitch_res;
	hb_mem_common_buf_t alpha_buffer = {0};
	hb_mem_common_buf_t beta_buffer = {0};

	for (i = 0; i < FLOW_NUMS; i++) {
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 10;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = pipe_id;
		TestContext[i].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[i].work_info.running = 1;
		context_info_check(&TestContext[i]);
	}
	// const char *gdc_cfgs_path[FLOW_NUMS] = {"/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_gdc_bind_stitch_apa/camera_0_gdc_layout.json",
	// 							"/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_gdc_bind_stitch_apa/camera_1_gdc_layout.json",
	// 							"/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_gdc_bind_stitch_apa/camera_2_gdc_layout.json",
	// 							"/app/testcase/S09_VPS/testsuite/cfg/hbn_4v_cpe4_ddr_gdc_bind_stitch_apa/camera_3_gdc_layout.json"};

	const char *gdc_cfgs_path = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	ASSERT_EQ(stitch_cfg_parser(stitch_cfg, &stitch_res), 0);
	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	if (cam_cfg_file)
		EXPECT_EQ(hbn_camera_init_cfg(cam_cfg_file), 0);
	//初始化GDC
	for (i = 0; i < FLOW_NUMS; i++) {
		if (vflow_fd[i] != 0) {
			sprintf(name, "gdc_cfg_index%d.bin", i);
			gdc_cfg_bin_gen(gdc_cfgs_path, name, (void **)&cfg_buf, &config_size);
			alloc_com_buffer(&config_bin[i], config_size, 1);
			memcpy(config_bin[i].virt_addr, cfg_buf, config_size);
			hbn_free_gdc_cfg(cfg_buf);
			cfg_buf = NULL;
			hb_mem_flush_buf_with_vaddr((uint64_t)config_bin[i].virt_addr, config_size);
			for (j = 0; j < HBN_MAX_VNODE_CONFIG; j++) {
				vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_GDC, j);
				if (vnode_fd > 0)
					break;
			}
			if (vnode_fd > 0) {
				hbn_vnode_get_attr(vnode_fd, &gdc_setting);
				gdc_setting.gdc_config.config_addr = config_bin[i].phys_addr;
				gdc_setting.gdc_config.config_size = config_bin[i].size;
				gdc_setting.binary_ion_id = config_bin[i].share_id;
				gdc_setting.binary_offset = config_bin[i].offset;
				hbn_vnode_set_attr_ex(vnode_fd, &gdc_setting);
			}
		}
	}

	//config stitch
	if (stitch_res.alpha_file_size != 0) {
		alloc_com_buffer(&alpha_buffer, stitch_res.alpha_file_size, 1);
		(void)load_file_2_buff(stitch_res.alpha_file, (char *)alpha_buffer.virt_addr, stitch_res.alpha_file_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)alpha_buffer.virt_addr, stitch_res.alpha_file_size);
	}
	if (stitch_res.beta_file_size != 0) {
		alloc_com_buffer(&beta_buffer, stitch_res.beta_file_size, 1);
		(void)load_file_2_buff(stitch_res.beta_file, (char *)beta_buffer.virt_addr, stitch_res.beta_file_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)beta_buffer.virt_addr, stitch_res.beta_file_size);
	}
	sth_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_STITCH, 0);
	struct stitch_base_attr base_attr;
	ASSERT_EQ(hbn_vnode_get_attr(sth_fd, &base_attr), 0);
	base_attr.alpha_lut.share_id = alpha_buffer.share_id;
	base_attr.alpha_lut.size = stitch_res.alpha_file_size;
	base_attr.beta_lut.share_id = beta_buffer.share_id;
	base_attr.beta_lut.size = stitch_res.beta_file_size;
	ASSERT_EQ(hbn_vnode_set_attr_ex(sth_fd, &base_attr), 0);

	//start flow
	for (i = 0; i < FLOW_NUMS; i++) {
		if (vflow_fd[i] != 0)
			hbn_vflow_start(vflow_fd[i]);
	}

	TestContext[0].work_info.priv_fd = sth_fd;
	pthread_create(&TestContext[0].work_info.thid, NULL, sth_data_reader_worker, (void *)(&TestContext[0]));

	sleep(TestContext[0].run_time);
	TestContext[0].work_info.running = 0;
	ASSERT_EQ(TestContext[0].error[TestContext[0].work_info.data_type], 0);
	vio_gtest_info("pipe(%d)Test STH feedback work thread%lu---try stop.\n", pipe_id,
		       TestContext[0].work_info.thid);
	pthread_join(TestContext[0].work_info.thid, NULL);
	for (i = 0; i < FLOW_NUMS; i++) {
		if (vflow_fd[i] != 0) {
			hbn_vflow_stop(vflow_fd[i]);
		}
	}
	for (i = 0; i < FLOW_NUMS; i++) {
		if (vflow_fd[i] != 0) {
			hbn_vflow_destroy(vflow_fd[i]);
			hb_mem_free_buf(config_bin[i].fd);
		}
	}
	vpm_hb_mem_deinit();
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
	sthattr->base_attr.roi_nums = 5;

	// src0 src1 dst ctl src01_yuv_gain
	sthattr->base_attr.blending[0].roi_index = 0;
	sthattr->base_attr.blending[0].blending_mode = 1;
	src0_index = sthattr->base_attr.blending[0].src0_index = 0;
	src1_index = sthattr->base_attr.blending[0].src1_index = 1;
	sthattr->base_attr.blending[0].uv_en = 1;
	sthattr->base_attr.blending[0].direct = 0;
	sthattr->base_attr.blending[0].margin = 0;
	sthattr->base_attr.blending[0].margin_inv = 128;
	sthattr->base_attr.blending[0].gain_src0_yuv[0] = 256;
	sthattr->base_attr.blending[0].gain_src1_yuv[0] = 256;
	sthattr->base_attr.blending[0].gain_src0_yuv[1] = 256;
	sthattr->base_attr.blending[0].gain_src1_yuv[1] = 256;
	sthattr->base_attr.blending[0].gain_src0_yuv[2] = 256;
	sthattr->base_attr.blending[0].gain_src1_yuv[2] = 256;
	sthattr->inch_attr[src0_index].rois[0].roi_index = 0;
	sthattr->inch_attr[src0_index].rois[0].roi_x = 0;
	sthattr->inch_attr[src0_index].rois[0].roi_y = 0;
	sthattr->inch_attr[src0_index].rois[0].roi_w = 1080;
	sthattr->inch_attr[src0_index].rois[0].roi_h = 540;
	sthattr->inch_attr[src1_index].rois[0].roi_index = 0;
	sthattr->inch_attr[src1_index].rois[0].roi_x = 0;
	sthattr->inch_attr[src1_index].rois[0].roi_y = 0;
	sthattr->inch_attr[src1_index].rois[0].roi_w = 1080;
	sthattr->inch_attr[src1_index].rois[0].roi_h = 540;
	sthattr->och_attr.rois[0].roi_index = 0;
	sthattr->och_attr.rois[0].roi_x = 0;
	sthattr->och_attr.rois[0].roi_y = 0;
	sthattr->och_attr.rois[0].roi_w = 1080;
	sthattr->och_attr.rois[0].roi_h = 540;

	// src0 src1 dst ctl src01_yuv_gain
	sthattr->base_attr.blending[1].roi_index = 1;
	sthattr->base_attr.blending[1].blending_mode = 2;
	src0_index = sthattr->base_attr.blending[1].src0_index = 2;
	src1_index = sthattr->base_attr.blending[1].src1_index = 1;
	sthattr->base_attr.blending[1].uv_en = 1;
	sthattr->base_attr.blending[1].direct = 0;
	sthattr->base_attr.blending[1].margin = 0;
	sthattr->base_attr.blending[1].margin_inv = 128;
	sthattr->base_attr.blending[1].gain_src0_yuv[0] = 256;
	sthattr->base_attr.blending[1].gain_src1_yuv[0] = 256;
	sthattr->base_attr.blending[1].gain_src0_yuv[1] = 256;
	sthattr->base_attr.blending[1].gain_src1_yuv[1] = 256;
	sthattr->base_attr.blending[1].gain_src0_yuv[2] = 256;
	sthattr->base_attr.blending[1].gain_src1_yuv[2] = 256;
	sthattr->inch_attr[src0_index].rois[1].roi_index = 1;
	sthattr->inch_attr[src0_index].rois[1].roi_x = 0;
	sthattr->inch_attr[src0_index].rois[1].roi_y = 0;
	sthattr->inch_attr[src0_index].rois[1].roi_w = 1080;
	sthattr->inch_attr[src0_index].rois[1].roi_h = 540;
	sthattr->inch_attr[src1_index].rois[1].roi_index = 1;
	sthattr->inch_attr[src1_index].rois[1].roi_x = 0;
	sthattr->inch_attr[src1_index].rois[1].roi_y = 0;
	sthattr->inch_attr[src1_index].rois[1].roi_w = 1080;
	sthattr->inch_attr[src1_index].rois[1].roi_h = 540;
	sthattr->och_attr.rois[1].roi_index = 1;
	sthattr->och_attr.rois[1].roi_x = 0;
	sthattr->och_attr.rois[1].roi_y = 540;
	sthattr->och_attr.rois[1].roi_w = 1080;
	sthattr->och_attr.rois[1].roi_h = 540;

	// src0 src1 dst ctl src01_yuv_gain
	sthattr->base_attr.blending[2].roi_index = 2;
	sthattr->base_attr.blending[2].blending_mode = 0;
	src0_index = sthattr->base_attr.blending[2].src0_index = 0;
	src1_index = sthattr->base_attr.blending[2].src1_index = 1;
	sthattr->base_attr.blending[2].uv_en = 1;
	sthattr->base_attr.blending[2].direct = 0;
	sthattr->base_attr.blending[2].margin = 0;
	sthattr->base_attr.blending[2].margin_inv = 128;
	sthattr->base_attr.blending[2].gain_src0_yuv[0] = 256;
	sthattr->base_attr.blending[2].gain_src1_yuv[0] = 256;
	sthattr->base_attr.blending[2].gain_src0_yuv[1] = 256;
	sthattr->base_attr.blending[2].gain_src1_yuv[1] = 256;
	sthattr->base_attr.blending[2].gain_src0_yuv[2] = 256;
	sthattr->base_attr.blending[2].gain_src1_yuv[2] = 256;
	sthattr->inch_attr[src0_index].rois[2].roi_index = 2;
	sthattr->inch_attr[src0_index].rois[2].roi_x = 0;
	sthattr->inch_attr[src0_index].rois[2].roi_y = 0;
	sthattr->inch_attr[src0_index].rois[2].roi_w = 840;
	sthattr->inch_attr[src0_index].rois[2].roi_h = 840;
	sthattr->inch_attr[src1_index].rois[2].roi_index = 2;
	sthattr->inch_attr[src1_index].rois[2].roi_x = 0;
	sthattr->inch_attr[src1_index].rois[2].roi_y = 0;
	sthattr->inch_attr[src1_index].rois[2].roi_w = 840;
	sthattr->inch_attr[src1_index].rois[2].roi_h = 840;
	sthattr->och_attr.rois[2].roi_index = 2;
	sthattr->och_attr.rois[2].roi_x = 1080;
	sthattr->och_attr.rois[2].roi_y = 0;
	sthattr->och_attr.rois[2].roi_w = 840;
	sthattr->och_attr.rois[2].roi_h = 840;

	// src0 src1 dst ctl src01_yuv_gain
	sthattr->base_attr.blending[3].roi_index = 3;
	sthattr->base_attr.blending[3].blending_mode = 3;
	src0_index = sthattr->base_attr.blending[3].src0_index = 1;
	src1_index = sthattr->base_attr.blending[3].src1_index = 1;
	sthattr->base_attr.blending[3].uv_en = 1;
	sthattr->base_attr.blending[3].direct = 0;
	sthattr->base_attr.blending[3].margin = 0;
	sthattr->base_attr.blending[3].margin_inv = 128;
	sthattr->base_attr.blending[3].gain_src0_yuv[0] = 256;
	sthattr->base_attr.blending[3].gain_src1_yuv[0] = 256;
	sthattr->base_attr.blending[3].gain_src0_yuv[1] = 256;
	sthattr->base_attr.blending[3].gain_src1_yuv[1] = 256;
	sthattr->base_attr.blending[3].gain_src0_yuv[2] = 256;
	sthattr->base_attr.blending[3].gain_src1_yuv[2] = 256;
	sthattr->inch_attr[src0_index].rois[3].roi_index = 3;
	sthattr->inch_attr[src0_index].rois[3].roi_x = 0;
	sthattr->inch_attr[src0_index].rois[3].roi_y = 0;
	sthattr->inch_attr[src0_index].rois[3].roi_w = 240;
	sthattr->inch_attr[src0_index].rois[3].roi_h = 240;
	sthattr->inch_attr[src1_index].rois[3].roi_index = 3;
	sthattr->inch_attr[src1_index].rois[3].roi_x = 0;
	sthattr->inch_attr[src1_index].rois[3].roi_y = 0;
	sthattr->inch_attr[src1_index].rois[3].roi_w = 240;
	sthattr->inch_attr[src1_index].rois[3].roi_h = 240;
	sthattr->och_attr.rois[3].roi_index = 3;
	sthattr->och_attr.rois[3].roi_x = 1080;
	sthattr->och_attr.rois[3].roi_y = 840;
	sthattr->och_attr.rois[3].roi_w = 240;
	sthattr->och_attr.rois[3].roi_h = 240;

	// src0 src1 dst ctl src01_yuv_gain
	sthattr->base_attr.blending[4].roi_index = 4;
	sthattr->base_attr.blending[4].blending_mode = 5;
	src0_index = sthattr->base_attr.blending[4].src0_index = 3;
	src1_index = sthattr->base_attr.blending[4].src1_index = 1;
	sthattr->base_attr.blending[4].uv_en = 1;
	sthattr->base_attr.blending[4].direct = 0;
	sthattr->base_attr.blending[4].margin = 0;
	sthattr->base_attr.blending[4].margin_inv = 128;
	sthattr->base_attr.blending[4].gain_src0_yuv[0] = 256;
	sthattr->base_attr.blending[4].gain_src1_yuv[0] = 256;
	sthattr->base_attr.blending[4].gain_src0_yuv[1] = 256;
	sthattr->base_attr.blending[4].gain_src1_yuv[1] = 256;
	sthattr->base_attr.blending[4].gain_src0_yuv[2] = 256;
	sthattr->base_attr.blending[4].gain_src1_yuv[2] = 256;
	sthattr->inch_attr[src0_index].rois[4].roi_index = 4;
	sthattr->inch_attr[src0_index].rois[4].roi_x = 0;
	sthattr->inch_attr[src0_index].rois[4].roi_y = 0;
	sthattr->inch_attr[src0_index].rois[4].roi_w = 600;
	sthattr->inch_attr[src0_index].rois[4].roi_h = 240;
	sthattr->inch_attr[src1_index].rois[4].roi_index = 4;
	sthattr->inch_attr[src1_index].rois[4].roi_x = 0;
	sthattr->inch_attr[src1_index].rois[4].roi_y = 0;
	sthattr->inch_attr[src1_index].rois[4].roi_w = 600;
	sthattr->inch_attr[src1_index].rois[4].roi_h = 240;
	sthattr->och_attr.rois[4].roi_index = 4;
	sthattr->och_attr.rois[4].roi_x = 1320;
	sthattr->och_attr.rois[4].roi_y = 840;
	sthattr->och_attr.rois[4].roi_w = 600;
	sthattr->och_attr.rois[4].roi_h = 240;
}

void sth_init_attr_4k(sthAttr *sthattr)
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
	sthattr->och_attr.width = 3840;
	sthattr->och_attr.height = 2160;
	sthattr->och_attr.strid[0] = 3840;
	sthattr->och_attr.strid[1] = 3840;
	sthattr->base_attr.roi_nums = 5;

	// src0 src1 dst ctl src01_yuv_gain
	sthattr->base_attr.blending[0].roi_index = 0;
	sthattr->base_attr.blending[0].blending_mode = 0;
	src0_index = sthattr->base_attr.blending[0].src0_index = 0;
	src1_index = sthattr->base_attr.blending[0].src1_index = 1;
	sthattr->base_attr.blending[0].uv_en = 1;
	sthattr->base_attr.blending[0].direct = 0;
	sthattr->base_attr.blending[0].margin = 0;
	sthattr->base_attr.blending[0].margin_inv = 128;
	sthattr->base_attr.blending[0].gain_src0_yuv[0] = 256;
	sthattr->base_attr.blending[0].gain_src1_yuv[0] = 256;
	sthattr->base_attr.blending[0].gain_src0_yuv[1] = 256;
	sthattr->base_attr.blending[0].gain_src1_yuv[1] = 256;
	sthattr->base_attr.blending[0].gain_src0_yuv[2] = 256;
	sthattr->base_attr.blending[0].gain_src1_yuv[2] = 256;
	sthattr->inch_attr[src0_index].rois[0].roi_index = 0;
	sthattr->inch_attr[src0_index].rois[0].roi_x = 0;
	sthattr->inch_attr[src0_index].rois[0].roi_y = 0;
	sthattr->inch_attr[src0_index].rois[0].roi_w = 1080;
	sthattr->inch_attr[src0_index].rois[0].roi_h = 1080;
	sthattr->inch_attr[src1_index].rois[0].roi_index = 0;
	sthattr->inch_attr[src1_index].rois[0].roi_x = 0;
	sthattr->inch_attr[src1_index].rois[0].roi_y = 0;
	sthattr->inch_attr[src1_index].rois[0].roi_w = 1080;
	sthattr->inch_attr[src1_index].rois[0].roi_h = 1080;
	sthattr->och_attr.rois[0].roi_index = 0;
	sthattr->och_attr.rois[0].roi_x = 0;
	sthattr->och_attr.rois[0].roi_y = 0;
	sthattr->och_attr.rois[0].roi_w = 1080;
	sthattr->och_attr.rois[0].roi_h = 1080;

	// src0 src1 dst ctl src01_yuv_gain
	sthattr->base_attr.blending[1].roi_index = 1;
	sthattr->base_attr.blending[1].blending_mode = 5;
	src0_index = sthattr->base_attr.blending[1].src0_index = 3;
	src1_index = sthattr->base_attr.blending[1].src1_index = 1;
	sthattr->base_attr.blending[1].uv_en = 1;
	sthattr->base_attr.blending[1].direct = 0;
	sthattr->base_attr.blending[1].margin = 30;
	sthattr->base_attr.blending[1].margin_inv = 128;
	sthattr->base_attr.blending[1].gain_src0_yuv[0] = 256;
	sthattr->base_attr.blending[1].gain_src1_yuv[0] = 256;
	sthattr->base_attr.blending[1].gain_src0_yuv[1] = 256;
	sthattr->base_attr.blending[1].gain_src1_yuv[1] = 256;
	sthattr->base_attr.blending[1].gain_src0_yuv[2] = 256;
	sthattr->base_attr.blending[1].gain_src1_yuv[2] = 256;
	sthattr->inch_attr[src0_index].rois[1].roi_index = 1;
	sthattr->inch_attr[src0_index].rois[1].roi_x = 0;
	sthattr->inch_attr[src0_index].rois[1].roi_y = 0;
	sthattr->inch_attr[src0_index].rois[1].roi_w = 840;
	sthattr->inch_attr[src0_index].rois[1].roi_h = 1080;
	sthattr->inch_attr[src1_index].rois[1].roi_index = 1;
	sthattr->inch_attr[src1_index].rois[1].roi_x = 0;
	sthattr->inch_attr[src1_index].rois[1].roi_y = 0;
	sthattr->inch_attr[src1_index].rois[1].roi_w = 840;
	sthattr->inch_attr[src1_index].rois[1].roi_h = 1080;
	sthattr->och_attr.rois[1].roi_index = 1;
	sthattr->och_attr.rois[1].roi_x = 1080;
	sthattr->och_attr.rois[1].roi_y = 0;
	sthattr->och_attr.rois[1].roi_w = 840;
	sthattr->och_attr.rois[1].roi_h = 1080;

	// src0 src1 dst ctl src01_yuv_gain
	sthattr->base_attr.blending[2].roi_index = 2;
	sthattr->base_attr.blending[2].blending_mode = 1;
	src0_index = sthattr->base_attr.blending[2].src0_index = 0;
	src1_index = sthattr->base_attr.blending[2].src1_index = 1;
	sthattr->base_attr.blending[2].uv_en = 1;
	sthattr->base_attr.blending[2].direct = 0;
	sthattr->base_attr.blending[2].margin = 30;
	sthattr->base_attr.blending[2].margin_inv = 128;
	sthattr->base_attr.blending[2].gain_src0_yuv[0] = 256;
	sthattr->base_attr.blending[2].gain_src1_yuv[0] = 256;
	sthattr->base_attr.blending[2].gain_src0_yuv[1] = 256;
	sthattr->base_attr.blending[2].gain_src1_yuv[1] = 256;
	sthattr->base_attr.blending[2].gain_src0_yuv[2] = 256;
	sthattr->base_attr.blending[2].gain_src1_yuv[2] = 256;
	sthattr->inch_attr[src0_index].rois[2].roi_index = 2;
	sthattr->inch_attr[src0_index].rois[2].roi_x = 0;
	sthattr->inch_attr[src0_index].rois[2].roi_y = 0;
	sthattr->inch_attr[src0_index].rois[2].roi_w = 1920;
	sthattr->inch_attr[src0_index].rois[2].roi_h = 1080;
	sthattr->inch_attr[src1_index].rois[2].roi_index = 2;
	sthattr->inch_attr[src1_index].rois[2].roi_x = 0;
	sthattr->inch_attr[src1_index].rois[2].roi_y = 0;
	sthattr->inch_attr[src1_index].rois[2].roi_w = 1920;
	sthattr->inch_attr[src1_index].rois[2].roi_h = 1080;
	sthattr->och_attr.rois[2].roi_index = 2;
	sthattr->och_attr.rois[2].roi_x = 1920;
	sthattr->och_attr.rois[2].roi_y = 0;
	sthattr->och_attr.rois[2].roi_w = 1920;
	sthattr->och_attr.rois[2].roi_h = 1080;

	// src0 src1 dst ctl src01_yuv_gain
	sthattr->base_attr.blending[3].roi_index = 3;
	sthattr->base_attr.blending[3].blending_mode = 2;
	src0_index = sthattr->base_attr.blending[3].src0_index = 0;
	src1_index = sthattr->base_attr.blending[3].src1_index = 3;
	sthattr->base_attr.blending[3].uv_en = 1;
	sthattr->base_attr.blending[3].direct = 0;
	sthattr->base_attr.blending[3].margin = 30;
	sthattr->base_attr.blending[3].margin_inv = 128;
	sthattr->base_attr.blending[3].gain_src0_yuv[0] = 256;
	sthattr->base_attr.blending[3].gain_src1_yuv[0] = 256;
	sthattr->base_attr.blending[3].gain_src0_yuv[1] = 256;
	sthattr->base_attr.blending[3].gain_src1_yuv[1] = 256;
	sthattr->base_attr.blending[3].gain_src0_yuv[2] = 256;
	sthattr->base_attr.blending[3].gain_src1_yuv[2] = 256;
	sthattr->inch_attr[src0_index].rois[3].roi_index = 3;
	sthattr->inch_attr[src0_index].rois[3].roi_x = 0;
	sthattr->inch_attr[src0_index].rois[3].roi_y = 0;
	sthattr->inch_attr[src0_index].rois[3].roi_w = 1920;
	sthattr->inch_attr[src0_index].rois[3].roi_h = 1080;
	sthattr->inch_attr[src1_index].rois[3].roi_index = 3;
	sthattr->inch_attr[src1_index].rois[3].roi_x = 0;
	sthattr->inch_attr[src1_index].rois[3].roi_y = 0;
	sthattr->inch_attr[src1_index].rois[3].roi_w = 1920;
	sthattr->inch_attr[src1_index].rois[3].roi_h = 1080;
	sthattr->och_attr.rois[3].roi_index = 3;
	sthattr->och_attr.rois[3].roi_x = 0;
	sthattr->och_attr.rois[3].roi_y = 1080;
	sthattr->och_attr.rois[3].roi_w = 1920;
	sthattr->och_attr.rois[3].roi_h = 1080;

	// src0 src1 dst ctl src01_yuv_gain
	sthattr->base_attr.blending[4].roi_index = 4;
	sthattr->base_attr.blending[4].blending_mode = 3;
	src0_index = sthattr->base_attr.blending[4].src0_index = 2;
	src1_index = sthattr->base_attr.blending[4].src1_index = 1;
	sthattr->base_attr.blending[4].uv_en = 1;
	sthattr->base_attr.blending[4].direct = 0;
	sthattr->base_attr.blending[4].margin = 30;
	sthattr->base_attr.blending[4].margin_inv = 128;
	sthattr->base_attr.blending[4].gain_src0_yuv[0] = 256;
	sthattr->base_attr.blending[4].gain_src1_yuv[0] = 256;
	sthattr->base_attr.blending[4].gain_src0_yuv[1] = 256;
	sthattr->base_attr.blending[4].gain_src1_yuv[1] = 256;
	sthattr->base_attr.blending[4].gain_src0_yuv[2] = 256;
	sthattr->base_attr.blending[4].gain_src1_yuv[2] = 256;
	sthattr->inch_attr[src0_index].rois[4].roi_index = 4;
	sthattr->inch_attr[src0_index].rois[4].roi_x = 0;
	sthattr->inch_attr[src0_index].rois[4].roi_y = 0;
	sthattr->inch_attr[src0_index].rois[4].roi_w = 1920;
	sthattr->inch_attr[src0_index].rois[4].roi_h = 1080;
	sthattr->inch_attr[src1_index].rois[4].roi_index = 4;
	sthattr->inch_attr[src1_index].rois[4].roi_x = 0;
	sthattr->inch_attr[src1_index].rois[4].roi_y = 0;
	sthattr->inch_attr[src1_index].rois[4].roi_w = 1920;
	sthattr->inch_attr[src1_index].rois[4].roi_h = 1080;
	sthattr->och_attr.rois[4].roi_index = 4;
	sthattr->och_attr.rois[4].roi_x = 1920;
	sthattr->och_attr.rois[4].roi_y = 1080;
	sthattr->och_attr.rois[4].roi_w = 1920;
	sthattr->och_attr.rois[4].roi_h = 1080;
}

void sth_init_attr_4k_3v(sthAttr *sthattr)
{
	uint32_t src1_index = 0, src0_index = 0;

	sthattr->base_attr.img_nums = 3;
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
	sthattr->och_attr.width = 3840;
	sthattr->och_attr.height = 2160;
	sthattr->och_attr.strid[0] = 3840;
	sthattr->och_attr.strid[1] = 3840;
	sthattr->base_attr.roi_nums = 5;

	// src0 src1 dst ctl src01_yuv_gain
	sthattr->base_attr.blending[0].roi_index = 0;
	sthattr->base_attr.blending[0].blending_mode = 0;
	src0_index = sthattr->base_attr.blending[0].src0_index = 0;
	src1_index = sthattr->base_attr.blending[0].src1_index = 1;
	sthattr->base_attr.blending[0].uv_en = 1;
	sthattr->base_attr.blending[0].direct = 0;
	sthattr->base_attr.blending[0].margin = 0;
	sthattr->base_attr.blending[0].margin_inv = 128;
	sthattr->base_attr.blending[0].gain_src0_yuv[0] = 256;
	sthattr->base_attr.blending[0].gain_src1_yuv[0] = 256;
	sthattr->base_attr.blending[0].gain_src0_yuv[1] = 256;
	sthattr->base_attr.blending[0].gain_src1_yuv[1] = 256;
	sthattr->base_attr.blending[0].gain_src0_yuv[2] = 256;
	sthattr->base_attr.blending[0].gain_src1_yuv[2] = 256;
	sthattr->inch_attr[src0_index].rois[0].roi_index = 0;
	sthattr->inch_attr[src0_index].rois[0].roi_x = 0;
	sthattr->inch_attr[src0_index].rois[0].roi_y = 0;
	sthattr->inch_attr[src0_index].rois[0].roi_w = 1080;
	sthattr->inch_attr[src0_index].rois[0].roi_h = 1080;
	sthattr->inch_attr[src1_index].rois[0].roi_index = 0;
	sthattr->inch_attr[src1_index].rois[0].roi_x = 0;
	sthattr->inch_attr[src1_index].rois[0].roi_y = 0;
	sthattr->inch_attr[src1_index].rois[0].roi_w = 1080;
	sthattr->inch_attr[src1_index].rois[0].roi_h = 1080;
	sthattr->och_attr.rois[0].roi_index = 0;
	sthattr->och_attr.rois[0].roi_x = 0;
	sthattr->och_attr.rois[0].roi_y = 0;
	sthattr->och_attr.rois[0].roi_w = 1080;
	sthattr->och_attr.rois[0].roi_h = 1080;

	// src0 src1 dst ctl src01_yuv_gain
	sthattr->base_attr.blending[1].roi_index = 1;
	sthattr->base_attr.blending[1].blending_mode = 5;
	src0_index = sthattr->base_attr.blending[1].src0_index = 2;
	src1_index = sthattr->base_attr.blending[1].src1_index = 1;
	sthattr->base_attr.blending[1].uv_en = 1;
	sthattr->base_attr.blending[1].direct = 0;
	sthattr->base_attr.blending[1].margin = 30;
	sthattr->base_attr.blending[1].margin_inv = 128;
	sthattr->base_attr.blending[1].gain_src0_yuv[0] = 256;
	sthattr->base_attr.blending[1].gain_src1_yuv[0] = 256;
	sthattr->base_attr.blending[1].gain_src0_yuv[1] = 256;
	sthattr->base_attr.blending[1].gain_src1_yuv[1] = 256;
	sthattr->base_attr.blending[1].gain_src0_yuv[2] = 256;
	sthattr->base_attr.blending[1].gain_src1_yuv[2] = 256;
	sthattr->inch_attr[src0_index].rois[1].roi_index = 1;
	sthattr->inch_attr[src0_index].rois[1].roi_x = 0;
	sthattr->inch_attr[src0_index].rois[1].roi_y = 0;
	sthattr->inch_attr[src0_index].rois[1].roi_w = 840;
	sthattr->inch_attr[src0_index].rois[1].roi_h = 1080;
	sthattr->inch_attr[src1_index].rois[1].roi_index = 1;
	sthattr->inch_attr[src1_index].rois[1].roi_x = 0;
	sthattr->inch_attr[src1_index].rois[1].roi_y = 0;
	sthattr->inch_attr[src1_index].rois[1].roi_w = 840;
	sthattr->inch_attr[src1_index].rois[1].roi_h = 1080;
	sthattr->och_attr.rois[1].roi_index = 1;
	sthattr->och_attr.rois[1].roi_x = 1080;
	sthattr->och_attr.rois[1].roi_y = 0;
	sthattr->och_attr.rois[1].roi_w = 840;
	sthattr->och_attr.rois[1].roi_h = 1080;

	// src0 src1 dst ctl src01_yuv_gain
	sthattr->base_attr.blending[2].roi_index = 2;
	sthattr->base_attr.blending[2].blending_mode = 1;
	src0_index = sthattr->base_attr.blending[2].src0_index = 0;
	src1_index = sthattr->base_attr.blending[2].src1_index = 1;
	sthattr->base_attr.blending[2].uv_en = 1;
	sthattr->base_attr.blending[2].direct = 0;
	sthattr->base_attr.blending[2].margin = 30;
	sthattr->base_attr.blending[2].margin_inv = 128;
	sthattr->base_attr.blending[2].gain_src0_yuv[0] = 256;
	sthattr->base_attr.blending[2].gain_src1_yuv[0] = 256;
	sthattr->base_attr.blending[2].gain_src0_yuv[1] = 256;
	sthattr->base_attr.blending[2].gain_src1_yuv[1] = 256;
	sthattr->base_attr.blending[2].gain_src0_yuv[2] = 256;
	sthattr->base_attr.blending[2].gain_src1_yuv[2] = 256;
	sthattr->inch_attr[src0_index].rois[2].roi_index = 2;
	sthattr->inch_attr[src0_index].rois[2].roi_x = 0;
	sthattr->inch_attr[src0_index].rois[2].roi_y = 0;
	sthattr->inch_attr[src0_index].rois[2].roi_w = 1920;
	sthattr->inch_attr[src0_index].rois[2].roi_h = 1080;
	sthattr->inch_attr[src1_index].rois[2].roi_index = 2;
	sthattr->inch_attr[src1_index].rois[2].roi_x = 0;
	sthattr->inch_attr[src1_index].rois[2].roi_y = 0;
	sthattr->inch_attr[src1_index].rois[2].roi_w = 1920;
	sthattr->inch_attr[src1_index].rois[2].roi_h = 1080;
	sthattr->och_attr.rois[2].roi_index = 2;
	sthattr->och_attr.rois[2].roi_x = 1920;
	sthattr->och_attr.rois[2].roi_y = 0;
	sthattr->och_attr.rois[2].roi_w = 1920;
	sthattr->och_attr.rois[2].roi_h = 1080;

	// src0 src1 dst ctl src01_yuv_gain
	sthattr->base_attr.blending[3].roi_index = 3;
	sthattr->base_attr.blending[3].blending_mode = 2;
	src0_index = sthattr->base_attr.blending[3].src0_index = 0;
	src1_index = sthattr->base_attr.blending[3].src1_index = 2;
	sthattr->base_attr.blending[3].uv_en = 1;
	sthattr->base_attr.blending[3].direct = 0;
	sthattr->base_attr.blending[3].margin = 30;
	sthattr->base_attr.blending[3].margin_inv = 128;
	sthattr->base_attr.blending[3].gain_src0_yuv[0] = 256;
	sthattr->base_attr.blending[3].gain_src1_yuv[0] = 256;
	sthattr->base_attr.blending[3].gain_src0_yuv[1] = 256;
	sthattr->base_attr.blending[3].gain_src1_yuv[1] = 256;
	sthattr->base_attr.blending[3].gain_src0_yuv[2] = 256;
	sthattr->base_attr.blending[3].gain_src1_yuv[2] = 256;
	sthattr->inch_attr[src0_index].rois[3].roi_index = 3;
	sthattr->inch_attr[src0_index].rois[3].roi_x = 0;
	sthattr->inch_attr[src0_index].rois[3].roi_y = 0;
	sthattr->inch_attr[src0_index].rois[3].roi_w = 1920;
	sthattr->inch_attr[src0_index].rois[3].roi_h = 1080;
	sthattr->inch_attr[src1_index].rois[3].roi_index = 3;
	sthattr->inch_attr[src1_index].rois[3].roi_x = 0;
	sthattr->inch_attr[src1_index].rois[3].roi_y = 0;
	sthattr->inch_attr[src1_index].rois[3].roi_w = 1920;
	sthattr->inch_attr[src1_index].rois[3].roi_h = 1080;
	sthattr->och_attr.rois[3].roi_index = 3;
	sthattr->och_attr.rois[3].roi_x = 0;
	sthattr->och_attr.rois[3].roi_y = 1080;
	sthattr->och_attr.rois[3].roi_w = 1920;
	sthattr->och_attr.rois[3].roi_h = 1080;

	// src0 src1 dst ctl src01_yuv_gain
	sthattr->base_attr.blending[4].roi_index = 4;
	sthattr->base_attr.blending[4].blending_mode = 3;
	src0_index = sthattr->base_attr.blending[4].src0_index = 2;
	src1_index = sthattr->base_attr.blending[4].src1_index = 1;
	sthattr->base_attr.blending[4].uv_en = 1;
	sthattr->base_attr.blending[4].direct = 0;
	sthattr->base_attr.blending[4].margin = 30;
	sthattr->base_attr.blending[4].margin_inv = 128;
	sthattr->base_attr.blending[4].gain_src0_yuv[0] = 256;
	sthattr->base_attr.blending[4].gain_src1_yuv[0] = 256;
	sthattr->base_attr.blending[4].gain_src0_yuv[1] = 256;
	sthattr->base_attr.blending[4].gain_src1_yuv[1] = 256;
	sthattr->base_attr.blending[4].gain_src0_yuv[2] = 256;
	sthattr->base_attr.blending[4].gain_src1_yuv[2] = 256;
	sthattr->inch_attr[src0_index].rois[4].roi_index = 4;
	sthattr->inch_attr[src0_index].rois[4].roi_x = 0;
	sthattr->inch_attr[src0_index].rois[4].roi_y = 0;
	sthattr->inch_attr[src0_index].rois[4].roi_w = 1920;
	sthattr->inch_attr[src0_index].rois[4].roi_h = 1080;
	sthattr->inch_attr[src1_index].rois[4].roi_index = 4;
	sthattr->inch_attr[src1_index].rois[4].roi_x = 0;
	sthattr->inch_attr[src1_index].rois[4].roi_y = 0;
	sthattr->inch_attr[src1_index].rois[4].roi_w = 1920;
	sthattr->inch_attr[src1_index].rois[4].roi_h = 1080;
	sthattr->och_attr.rois[4].roi_index = 4;
	sthattr->och_attr.rois[4].roi_x = 1920;
	sthattr->och_attr.rois[4].roi_y = 1080;
	sthattr->och_attr.rois[4].roi_w = 1920;
	sthattr->och_attr.rois[4].roi_h = 1080;
}

void *sth_ex_buf_muti_thread_test_worker(void *arg)
{
	char name[64] = { 0 };
	stitch_resource_t *stitch_res = (stitch_resource_t *)arg;
	frame_t src_frame[4] = {0};
	frame_t dst_frame;
	hb_mem_common_buf_t alpha_buffer = {0};
	hb_mem_common_buf_t beta_buffer = {0};
	sthAttr *sthattr;
	int32_t i, ret, loop = 0;
	int32_t sth_handle, src_nums;
	void *outbufferY = {NULL};
	void *outbufferUv = {NULL};
	void *inputbufferY[4] = {NULL};
	void *inputbufferUv[4] = {NULL};
	sth_handle = stitch_res->ctx.work_info.pipe_id;
	lut_table_t *lut_table;

	sthattr = &stitch_res->sthattr;
	struct stitch_base_attr *base_attr = &sthattr->base_attr;
	src_nums = sthattr->base_attr.img_nums;

	for (i = 0; i < src_nums; i++) {
		stitch_memory_allocator(rand()%3, sthattr->inch_attr[i].width, sthattr->inch_attr[i].height, &src_frame[i]);
		read_yuv420_file(stitch_res->test_image_file[i], src_frame[i].virt_y_addr,
						src_frame[i].virt_uv_addr, src_frame[i].y_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_frame[i].virt_y_addr, src_frame[i].y_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_frame[i].virt_uv_addr, src_frame[i].uv_size);
		inputbufferY[i] = (void*)src_frame[i].virt_y_addr;
		inputbufferUv[i] = (void*)src_frame[i].virt_uv_addr;
	}

	if (stitch_res->alpha_file_size != 0) {
		alloc_com_buffer(&alpha_buffer, stitch_res->alpha_file_size, 1);
		(void)load_file_2_buff(stitch_res->alpha_file, (char *)alpha_buffer.virt_addr, stitch_res->alpha_file_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)alpha_buffer.virt_addr, stitch_res->alpha_file_size);
	}
	if (stitch_res->beta_file_size != 0) {
		alloc_com_buffer(&beta_buffer, stitch_res->beta_file_size, 1);
		(void)load_file_2_buff(stitch_res->beta_file, (char *)beta_buffer.virt_addr, stitch_res->beta_file_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)beta_buffer.virt_addr, stitch_res->beta_file_size);
	}
	base_attr->alpha_lut.share_id = alpha_buffer.share_id;
	base_attr->alpha_lut.size = stitch_res->alpha_file_size;
	base_attr->beta_lut.share_id = beta_buffer.share_id;
	base_attr->beta_lut.size = stitch_res->beta_file_size;

	while (stitch_res->ctx.work_info.running != 0) {
		stitch_memory_allocator(rand()%3, sthattr->och_attr.width, sthattr->och_attr.height, &dst_frame);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_frame.virt_y_addr, dst_frame.y_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_frame.virt_uv_addr, dst_frame.uv_size);
		outbufferY = (void*)dst_frame.virt_y_addr;
		outbufferUv = (void*)dst_frame.virt_uv_addr;
		ret = sthProcessImage(sth_handle, inputbufferY, inputbufferUv, sthattr, outbufferY, outbufferUv);
		if (ret != 0) {
			vio_gtest_info("sthProcessImage fail, ret = %d\n", ret);
			stitch_res->ctx.error[0] += 1;
			break;
		}
		hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_frame.virt_y_addr, dst_frame.y_size);
		hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_frame.virt_uv_addr, dst_frame.uv_size);
		sprintf(name, "thread%lu_dst_w%d_h%d_cnt%d.yuv", pthread_self(), sthattr->och_attr.width, sthattr->och_attr.height,
			loop);
		if (stitch_res->ctx.need_dump) {
			dumpToFile2plane(name, (char *)(dst_frame.virt_y_addr),
					 (char *)(dst_frame.virt_uv_addr), dst_frame.y_size,
					 dst_frame.uv_size);
		}
		stitch_memory_free(&dst_frame);
		loop++;
	}
	return NULL;
}

TEST_F(VpmSthTest, sth_ex_buf_muti_thread_test)
{
	uint32_t index = 0, hw_id = 0;
	hbn_vnode_handle_t sth_handle;
	stitch_resource_t mut_stitch_res[16];
	char test_image_file[STITCH_MAX_SRC_NUM][100]= {
		{"/app/testcase/S09_VPS/testsuite/res/stitch/bingbg01_w2000_h2000.yuv"},
		{"/app/testcase/S09_VPS/testsuite/res/stitch/bingbg02_w2000_h2000.yuv"},
		{"/app/testcase/S09_VPS/testsuite/res/stitch/bingbg03_w2000_h2000.yuv"},
		{"/app/testcase/S09_VPS/testsuite/res/stitch/bingbg04_w2000_h2000.yuv"},
	};
	char alpha_beta_file[4][100] = {
		{"/app/testcase/S09_VPS/testsuite/res/stitch/alpha_lut_1080p.bin"},
        {"/app/testcase/S09_VPS/testsuite/res/stitch/beta_lut_1080p.bin"},
		{"/app/testcase/S09_VPS/testsuite/res/stitch/alpha_lut_4k.bin"},
		{"/app/testcase/S09_VPS/testsuite/res/stitch/beta_lut_4k.bin"}
	};

	sth_handle = sthInit(hw_id);
	while (index < 3) {
		memset(&mut_stitch_res[index], 0, sizeof(stitch_resource_t));
		mut_stitch_res[index].ctx.run_time = 10;
		mut_stitch_res[index].ctx.need_dump = 0;
		mut_stitch_res[index].ctx.work_info.running = 1;
		mut_stitch_res[index].ctx.work_info.pipe_id = sth_handle;
		for (int i = 0; i < STITCH_MAX_SRC_NUM; i++) {
			strncpy(mut_stitch_res[index].test_image_file[i], test_image_file[i], 100);
		}
		context_info_check(&mut_stitch_res[index].ctx);
		if (index == 0) {
			// 4k 4v
			sth_init_attr_4k(&mut_stitch_res[index].sthattr);
			strncpy(mut_stitch_res[index].alpha_file, alpha_beta_file[2], sizeof(mut_stitch_res[index].alpha_file));
			strncpy(mut_stitch_res[index].beta_file, alpha_beta_file[3], sizeof(mut_stitch_res[index].beta_file));
			mut_stitch_res[index].alpha_file_size = 5054400;
			mut_stitch_res[index].beta_file_size = 2073600;
		} else if (index == 1) {
			// 1080p 4v
			sth_init_attr_1080p(&mut_stitch_res[index].sthattr);
			strncpy(mut_stitch_res[index].alpha_file, alpha_beta_file[0], sizeof(mut_stitch_res[index].alpha_file));
			strncpy(mut_stitch_res[index].beta_file, alpha_beta_file[1], sizeof(mut_stitch_res[index].beta_file));
			mut_stitch_res[index].alpha_file_size = 1310400;
			mut_stitch_res[index].beta_file_size = 583200;
		} else if (index == 2) {
			//4k 3v
			sth_init_attr_4k_3v(&mut_stitch_res[index].sthattr);
			strncpy(mut_stitch_res[index].alpha_file, alpha_beta_file[2], sizeof(mut_stitch_res[index].alpha_file));
			strncpy(mut_stitch_res[index].beta_file, alpha_beta_file[3], sizeof(mut_stitch_res[index].beta_file));
			mut_stitch_res[index].alpha_file_size = 5054400;
			mut_stitch_res[index].beta_file_size = 2073600;
		}
		pthread_create(&mut_stitch_res[index].ctx.work_info.thid, NULL, sth_ex_buf_muti_thread_test_worker,
			       (void *)(&mut_stitch_res[index]));
		index++;
	}
	sleep(mut_stitch_res[0].ctx.run_time);
	for (int i = 0; i < index; i++) {
		mut_stitch_res[i].ctx.work_info.running = 0;
		vio_gtest_info("Test sth_vapi_test_worker thread%lu---try stop.\n",
			       mut_stitch_res[i].ctx.work_info.thid);
		pthread_join(mut_stitch_res[i].ctx.work_info.thid, NULL);
		ASSERT_EQ(mut_stitch_res[i].ctx.error[0], 0);
	}
	ASSERT_EQ(sthDeinit(sth_handle), 0);
}

void *sth_feedback_ex_common_buf_thread(void *arg)
{
	int32_t i = 0, ret, size;
	int32_t sth_handle, src_nums;
	hb_mem_common_buf_t src_img[4] = { 0 };
	hb_mem_common_buf_t dst_img = { 0 };
	void *outbufferY = {NULL};
	void *outbufferUv = {NULL};
	void *inputbufferY[4] = {NULL};
	void *inputbufferUv[4] = {NULL};
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;
	sth_handle = info->pipe_id;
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
	char alpha_beta_file[4][100] = {
		{"/app/testcase/S09_VPS/testsuite/res/stitch/alpha_lut_1080p.bin"},
        {"/app/testcase/S09_VPS/testsuite/res/stitch/beta_lut_1080p.bin"},
		{"/app/testcase/S09_VPS/testsuite/res/stitch/alpha_lut_4k.bin"},
		{"/app/testcase/S09_VPS/testsuite/res/stitch/beta_lut_4k.bin"}
	};

	// 1080p test
	memset(&sthattr, 0, sizeof(sthAttr));
	alpha_file_size = 1310400;
	beta_file_size = 583200;
	sth_init_attr_1080p(&sthattr);
	src_nums = sthattr.base_attr.img_nums;
	for (i = 0; i < 1; i++) {
		size = sthattr.inch_attr[i].width*sthattr.inch_attr[i].height;
		for (i = 0; i < src_nums; i++) {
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

		size = sthattr.och_attr.width*sthattr.och_attr.height;
		alloc_com_buffer(&dst_img, size*3/2, 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_img.virt_addr, size*3/2);
		outbufferY = (void*)dst_img.virt_addr;
		outbufferUv = (void*)(dst_img.virt_addr + size);

		ret = sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &sthattr, outbufferY, outbufferUv);
		if (ret != 0) {
			vio_gtest_info("sthProcessImage fail, ret = %d\n", ret);
			context->error[info->data_type]++;
		}
		sprintf(name, "thread%lu_dst_w%d_h%d_loop%d.yuv", pthread_self(), sthattr.och_attr.width, sthattr.och_attr.height,
			i);
		if (context->need_dump) {
			dumpToFile2plane(name, (char *)(dst_img.virt_addr),
					(char *)(dst_img.virt_addr + size), size, size/2);
		}

		hb_mem_free_buf(dst_img.fd);
		for (i = 0; i < src_nums; i++) {
			hb_mem_free_buf(src_img[i].fd);
		}
		vpm_hb_mem_deinit();
	}

	return NULL;
}

TEST_F(VpmSthTest, sth_ex_common_buf_api_process)
{
	uint32_t hw_id = 0;
	hbn_vnode_handle_t sth_handle;
	vpm_test_context TestContext;
	int32_t ret;

	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	sth_handle = sthInit(hw_id);
	if (sth_handle != 0) {
		TestContext.work_info.pipe_id = sth_handle;
		ret = pthread_create(&TestContext.work_info.thid, NULL, sth_feedback_ex_common_buf_thread,
				     (void *)(&TestContext));
		ASSERT_EQ(ret, 0);
	}
	sleep(TestContext.run_time);
	TestContext.work_info.running = 0;
	pthread_join(TestContext.work_info.thid, NULL);
	ASSERT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);
	vio_gtest_info("hw_id %d Test sth work thread %lu---join done.\n", hw_id, TestContext.work_info.thid);

	ASSERT_EQ(sthDeinit(sth_handle), 0);
	vio_gtest_info("sthDeinit done hw_id %d.\n", hw_id);
	sleep(1);
}

void *sth_feedback_ex_graphic_buf_thread(void *arg)
{
	int32_t i, loop, ret;
	int32_t src_nums;
	hbn_vnode_handle_t sth_handle;
	hbn_vnode_image_t src_img[4] = { 0 };
	hbn_vnode_image_t dst_img = { 0 };
	void *outbufferY = {NULL};
	void *outbufferUv = {NULL};
	void *inputbufferY[4] = {NULL};
	void *inputbufferUv[4] = {NULL};
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;
	sth_handle = info->pipe_id;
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
	char alpha_beta_file[4][100] = {
		{"/app/testcase/S09_VPS/testsuite/res/stitch/alpha_lut_1080p.bin"},
        {"/app/testcase/S09_VPS/testsuite/res/stitch/beta_lut_1080p.bin"},
		{"/app/testcase/S09_VPS/testsuite/res/stitch/alpha_lut_4k.bin"},
		{"/app/testcase/S09_VPS/testsuite/res/stitch/beta_lut_4k.bin"}
	};

	// 1080p test
	memset(&sthattr, 0, sizeof(sthAttr));
	sth_init_attr_1080p(&sthattr);
	src_nums = sthattr.base_attr.img_nums;
	alpha_file_size = 1310400;
	beta_file_size = 583200;
	for (loop = 0; loop < 1; loop++) {
		for (i = 0; i < src_nums; i++) {
			alloc_graphic_buffer(&src_img[i], sthattr.inch_attr[i].width, sthattr.inch_attr[i].height, 1, MEM_PIX_FMT_NV12);
			read_yuv420_file(test_image_file[i], (char *)src_img[i].buffer.virt_addr[0],
					 (char *)src_img[i].buffer.virt_addr[1], src_img[i].buffer.size[0]);
			hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[0], src_img[i].buffer.size[0]);
			hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[1], src_img[i].buffer.size[1]);
			inputbufferY[i] = (void*)src_img[i].buffer.virt_addr[0];
			inputbufferUv[i] = (void*)src_img[i].buffer.virt_addr[1];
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
		//base_attr->alpha_lut.share_id = alpha_buffer.share_id;
		base_attr->alpha_lut.vaddr = (uint64_t)alpha_buffer.virt_addr;
		base_attr->alpha_lut.size = alpha_file_size;
		base_attr->beta_lut.share_id = beta_buffer.share_id;
		base_attr->beta_lut.size = beta_file_size;
		alloc_graphic_buffer(&dst_img, sthattr.och_attr.width, sthattr.och_attr.height, 1, MEM_PIX_FMT_NV12);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[0], dst_img.buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[1], dst_img.buffer.size[1]);
		outbufferY = (void*)dst_img.buffer.virt_addr[0];
		outbufferUv = (void*)dst_img.buffer.virt_addr[1];

		ret = sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &sthattr, outbufferY, outbufferUv);
		if (ret != 0) {
			vio_gtest_info("sthProcessImage fail, ret = %d\n", ret);
			context->error[info->data_type]++;
		}
		hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[0], dst_img.buffer.size[0]);
		hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[1], dst_img.buffer.size[1]);
		sprintf(name, "thread%lu_dst_w%d_h%d_loop%d.yuv", pthread_self(), sthattr.och_attr.width,
			sthattr.och_attr.height, loop);
		if (context->need_dump) {
			dumpToFile2plane(name, (char *)(dst_img.buffer.virt_addr[0]),
					(char *)(dst_img.buffer.virt_addr[1]), dst_img.buffer.size[0],
					dst_img.buffer.size[1]);
		}
		usleep(TEST_SLEEP_TIME);
	}

	// 4k test
	sth_init_attr_4k(&sthattr);
	alpha_file_size = 5054400;
	beta_file_size = 2073600;
	if (alpha_file_size != 0) {
		alloc_com_buffer(&alpha_buffer, alpha_file_size, 1);
		(void)load_file_2_buff(alpha_beta_file[2], (char *)alpha_buffer.virt_addr, alpha_file_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)alpha_buffer.virt_addr, alpha_file_size);
	}
	if (beta_file_size != 0) {
		alloc_com_buffer(&beta_buffer, beta_file_size, 1);
		(void)load_file_2_buff(alpha_beta_file[3], (char *)beta_buffer.virt_addr, beta_file_size);
		hb_mem_flush_buf_with_vaddr((uint64_t)beta_buffer.virt_addr, beta_file_size);
	}
	base_attr->alpha_lut.share_id = alpha_buffer.share_id;
	base_attr->alpha_lut.size = alpha_file_size;
	base_attr->beta_lut.share_id = beta_buffer.share_id;
	base_attr->beta_lut.size = beta_file_size;
	alloc_graphic_buffer(&dst_img, sthattr.och_attr.width, sthattr.och_attr.height, 1, MEM_PIX_FMT_NV12);
	hb_mem_flush_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[0], dst_img.buffer.size[0]);
	hb_mem_flush_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[1], dst_img.buffer.size[1]);
	outbufferY = (void*)dst_img.buffer.virt_addr[0];
	outbufferUv = (void*)dst_img.buffer.virt_addr[1];
	ret = sthProcessImage(sth_handle, inputbufferY, inputbufferUv, &sthattr, outbufferY, outbufferUv);
	vio_gtest_info("sthProcessImage ret = %d\n", ret);
    if (ret != 0) {
		vio_gtest_info("sthProcessImage fail, ret = %d\n", ret);
		context->error[info->data_type]++;
	}
	usleep(TEST_SLEEP_TIME);
	hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[0], dst_img.buffer.size[0]);
	hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_img.buffer.virt_addr[1], dst_img.buffer.size[1]);
	sprintf(name, "thread%lu_dst_w%d_h%d.yuv", pthread_self(), sthattr.och_attr.width, sthattr.och_attr.height);
	if (context->need_dump) {
		dumpToFile2plane(name, (char *)(dst_img.buffer.virt_addr[0]),
				(char *)(dst_img.buffer.virt_addr[1]), dst_img.buffer.size[0],
				dst_img.buffer.size[1]);
	}

	for (i = 0; i < src_nums; i++) {
		hb_mem_free_buf(src_img[i].buffer.fd[0]);
	}
	hb_mem_free_buf(dst_img.buffer.fd[0]);
	vpm_hb_mem_deinit();
	return NULL;
}

TEST_F(VpmSthTest, sth_ex_graphic_buf_api_process)
{
	uint32_t hw_id = 0;
	hbn_vnode_handle_t sth_handle;
	vpm_test_context TestContext;
	int32_t ret;

	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 5;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	sth_handle = sthInit(hw_id);
	if (sth_handle != 0) {
		TestContext.work_info.pipe_id = sth_handle;
		ret = pthread_create(&TestContext.work_info.thid, NULL, sth_feedback_ex_graphic_buf_thread,
				     (void *)(&TestContext));
		ASSERT_EQ(ret, 0);
	}
	sleep(TestContext.run_time);
	TestContext.work_info.running = 0;
	pthread_join(TestContext.work_info.thid, NULL);
	ASSERT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);
	vio_gtest_info("hw_id %d Test sth work thread %lu---join done.\n", hw_id, TestContext.work_info.thid);

	ASSERT_EQ(sthDeinit(sth_handle), 0);
	vio_gtest_info("sthDeinit done hw_id %d.\n", hw_id);
	sleep(1);
}
