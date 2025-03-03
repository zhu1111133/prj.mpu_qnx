#include <cstdint>
#include <cstdio>
#include <errno.h>
#include <gtest/gtest.h>
#include <sstream>
#include <string.h>
#include <string>
#include <time.h>
#include <unistd.h>
#include <map>
#include <functional>
#include <thread>
#include <vector>
#include <algorithm>

#include "idu_interface.h"
#include "hbn_idu_cfg.h"
#include "hbn_vpf_interface.h"
#include "hb_camera_interface.h"


#include "hb_mem_mgr.h"
#include "pattern.h"
#include "format.h"
#include "check.h"
#include "hbmem_buffers.h"
#include "test_log_utils.h"
#include "display_vnode_test.h"


using namespace ::testing;

class DispVnodeFuncTest : public testing::Test {
    protected:
	virtual void SetUp()
	{
		pthread_mutex_init(&vnode_lock, NULL);
		disp_hb_mem_init();
		camera_param = (disp_camera_param_t *)malloc(sizeof(disp_camera_param_t));
	}

	virtual void TearDown()
	{
		hb_mem_module_close();
		pthread_mutex_destroy(&vnode_lock);
		free(camera_param);
	}

    public:
	pthread_mutex_t vnode_lock;
};

static int32_t camera_vflow_init_all(disp_camera_param_t *camera)
{
	int32_t ret = 0;
	uint32_t i, j;
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0};

	if (loop_back == 0)
		return ret;

	disp_gtest_dbg("hbn_vflow_create_cfg(%s)\n", camera->vpm_cfg);
	ret = hbn_vflow_create_cfg(camera->vpm_cfg,vflow_fd);
	if (ret < 0) {
		disp_gtest_err("hbn_vflow_create_cfg(%s) error %d\n", camera->vpm_cfg, ret);
		return ret;
	}

	for (i = 0; i < MAX_DISP_NUM; i++) {
		if (camera->param[i] != NULL) {
			for (j = 0; j < HBN_VFLOW_PIPELINE_MAX; j++) {
				if (vflow_fd[j] != 0) {
					camera->vflow_fd[i] = vflow_fd[j];
					vflow_fd[j] = 0;
					break;
				}
			}
		}
	}

	disp_gtest_dbg("hbn_camera_init_cfg(%s)\n", camera->camera_cfg);
	ret = hbn_camera_init_cfg(camera->camera_cfg);
	if (ret < 0) {
		disp_gtest_err("hbn_camera_init_cfg(%s) error %d\n", camera->camera_cfg, ret);
		for (i = 0; i < MAX_DISP_NUM; i++) {
			if (camera->vflow_fd[i] != 0) {
				hbn_vflow_destroy(camera->vflow_fd[i]);
			}
		}
	}

	return ret;
}

static void camera_vflow_destroy_all(disp_camera_param_t *camera)
{
	uint32_t i;

	for (i = 0; i < MAX_DISP_NUM; i++) {
		if (camera->vflow_fd[i] != 0) {
			disp_gtest_dbg("hbn_vflow_destroy(%d: 0x%lx) ...", i, camera->vflow_fd[i]);
			hbn_vflow_destroy(camera->vflow_fd[i]);
		}
	}
}

static int32_t camera_vflow_start_all(disp_camera_param_t *camera)
{
	int32_t ret = 0;
	uint32_t start_cnt = 0;
	uint32_t i;

	for (i = 0; i < MAX_DISP_NUM; i++) {
		if (camera->vflow_fd[i] != 0 && camera->param[i] != NULL) {
			disp_gtest_dbg("hbn_vflow_start(%d: 0x%lx) ...\n", i, camera->vflow_fd[i]);
			ret = hbn_vflow_start(camera->vflow_fd[i]);
			if (ret < 0) {
				camera->ret = ret;
				while (i > 0) {
					i--;
					if (camera->vflow_fd[i] != 0 && camera->param[i] != NULL)
						hbn_vflow_stop(camera->vflow_fd[i]);
				}
				break;
			}
			start_cnt++;
		} else {
			disp_gtest_dbg("%d:vflow fd %d", i, camera->vflow_fd[i]);
		}
	}

	if (start_cnt == 0) {
		disp_gtest_err("camera flow start failed");
		return -1;
	}

	return ret;
}

void camera_vflow_stop_all(disp_camera_param_t *camera)
{
	uint32_t i;

	for (i = 0; i < MAX_DISP_NUM; i++) {
		if (camera->vflow_fd[i] != 0) {
			disp_gtest_dbg("hbn_vflow_stop(%d: 0x%lx)\n", i, camera->vflow_fd[i]);
			hbn_vflow_stop(camera->vflow_fd[i]);
		}
	}
}

static int32_t camera_vflow_frame_handle(disp_test_params_t *param)
{
	int32_t ret, j;
	hbn_vnode_handle_t vfd = param->vin_fd;
	hbn_vnode_image_t img = { 0 };
	hbn_frame_info_t *info = &img.info;
	hb_mem_graphic_buf_t *buf = &img.buffer;
	uint32_t ochn = VIN_MAIN_FRAME;
	uint32_t timeout = 1000;
	char dump_name[128];
	char name[300];
	uint32_t frame_dump = 0;
	uint32_t size;
	struct timespec get, rel;
	const char *ftype;

	disp_gtest_dbg("try to get cim frame\n");
	ret = hbn_vnode_getframe(vfd, ochn, timeout, &img);
	if (ret < 0) {
		disp_gtest_err("failed get vin frame\n");
		return ret;
	}
	clock_gettime(CLOCK_MONOTONIC, &get);

	if (param->dump) {
		if (ochn == VIN_MAIN_FRAME) {
			if (buf->format < MEM_PIX_FMT_YUV420P)
				ftype = "rgb";
			else if (buf->format < MEM_PIX_FMT_RAW8)
				ftype = "yuv";
			else
				ftype = "raw";
		}

		snprintf(dump_name, sizeof(dump_name), "p%d_vin_%dx%d_d%d_f%u_t%lu.%s",
			param->loop_flow_id, buf->width, buf->height,
				frame_dump, info->frame_id, info->timestamps, ftype);
		disp_save_file(dump_name, img.buffer.virt_addr, img.buffer.size, img.buffer.plane_cnt);
		frame_dump++;
		param->dump--;
	}

	if (param->check_md5) {
		size = 0;
		for (j = 0; j < buf->plane_cnt; j++) {
			size += buf->size[j];
		}
		ret = disp_compare_md5_v3(buf->virt_addr[0], size, param->md5);
		if (ret) {
			disp_gtest_err("Compare output md5 failed[%d]", ret);
			snprintf(name, sizeof(name), "/userdata/idu%d_md5err_%s.bin", param->idu_id, &vnode_cfg[50]);
			disp_save_file(name, buf->virt_addr, buf->size, buf->plane_cnt);
		}
	}

	clock_gettime(CLOCK_MONOTONIC, &rel);
	disp_gtest_dbg("try release cim frame, hold time %ldus",
						(rel.tv_sec*1000000 + rel.tv_nsec/1000)
						- (get.tv_sec*1000000 + get.tv_nsec/1000));
	hbn_vnode_releaseframe(vfd, ochn, &img);

	return ret;
}

void *camera_vflow_frame_thread(void *arg)
{
	int32_t ret;
	disp_test_params_t *param = (disp_test_params_t *)arg;
	char tname[32];
	uint32_t frame_cnt = 0, get_cnt = 0;

	if ((param == NULL) || (param->loop_flow_id >= MAX_DISP_NUM)) {
		return NULL;
	}

	param->vin_fd = hbn_vflow_get_vnode_handle(param->loop_vflow_fd, HB_VIN, 0);
	if (param->vin_fd <= 0U) {
		pr_err("hbn_vflow_get_vnode_handle(%d: 0x%lx) error\n", param->loop_flow_id, param->loop_vflow_fd);
		param->ret = param->vin_fd;
		param->flow_end = 1;
		return NULL;
	}

	snprintf(tname, sizeof(tname), "idu_cam%d:vflow", param->loop_flow_id);

	disp_gtest_dbg("thread %s work\n", tname);
	for (frame_cnt = 0; frame_cnt < param->loop_cnt; frame_cnt++) {
		ret = camera_vflow_frame_handle(param);
		if (ret != 0) {
			disp_gtest_err("loop back frame handle error\n");
			param->ret = ret;
			usleep(1*1000);
		} else {
			get_cnt++;
		}
		if (frame_cnt % 100 == 0 && frame_cnt != 0) {
			disp_gtest_info("thread %s: Loop[%d] GET[%d]\n", tname, frame_cnt, get_cnt);
		}
	}
	param->flow_end = 1;
	disp_gtest_dbg("thread %s exit. Loop[%d] GET[%d]\n", tname, frame_cnt, get_cnt);

	return NULL;
}

static void* camera_start_thread(void* data)
{
	int32_t ret = 0;
	uint32_t i = 0;
	disp_camera_param_t *camera = (disp_camera_param_t *)data;

	ret = camera_vflow_start_all(camera);
	if (ret < 0) {
		disp_gtest_err("vflow_start_all() error %d\n", ret);
		hbn_camera_init_cfg(NULL);
		camera_vflow_destroy_all(camera);
		camera->ret = ret;
		for (i = 0; i < MAX_DISP_NUM; i++) {
			if (camera->param[i] == NULL)
				continue;
			camera->param[i]->flow_end = 1;
		}
		return NULL;
	}

	disp_gtest_dbg("camera start success\n");

	for (i = 0; i < MAX_DISP_NUM; i++) {
		if (camera->param[i] == NULL)
			continue;
		camera->param[i]->loop_vflow_fd = camera->vflow_fd[i];
		camera->param[i]->loop_flow_id = i;
		pthread_create(&camera->param[i]->loop_thread_id, NULL, camera_vflow_frame_thread,
			(void *)camera->param[i]);
	}


	return NULL;
}

static int32_t camera_loopback_start(disp_camera_param_t *camera)
{
	int32_t ret = 0;

	ret = pthread_create(&camera->camera_start_thread_id, NULL, camera_start_thread,
					(void *)(camera));

	return ret;
}

static
std::map<std::string, std::function<void (channel_base_cfg_t &)>> channel_base_cfg_modifiers = {
	{"enable", [](channel_base_cfg_t &cfg)
		{
			cfg.enable = 0;
		}
	},
	{"crop", [](channel_base_cfg_t &cfg)
		{
			cfg.crop_width = cfg.width / 2;
			cfg.crop_height = cfg.height / 2;
		}
	},
	{"crop-x", [](channel_base_cfg_t &cfg)
		{
			cfg.crop_width = cfg.width / 2;
		}
	},
	{"crop-y", [](channel_base_cfg_t &cfg)
		{
			cfg.crop_height = cfg.height / 2;
		}
	},
	{"xpos", [](channel_base_cfg_t &cfg)
		{
			cfg.xposition = 100;
			cfg.crop_width -= 100;
			cfg.dst_width -= 100;
		}
	},
	{"ypos", [](channel_base_cfg_t &cfg)
		{
			cfg.yposition = 100;
			cfg.crop_height -= 100;
		}
	},
	{"alpha", [](channel_base_cfg_t &cfg)
		{
			cfg.alpha_en = 1;
			cfg.alpha = 128;
		}
	},
	{"ov-mode", [](channel_base_cfg_t &cfg)
		{
			cfg.ov_en = 1;
			cfg.ov_mode = 1;
		}
	},
	{"global-alpha", [](channel_base_cfg_t &cfg)
		{
			cfg.global_alpha = 1;
		}
	},
	{"rotation-x", [](channel_base_cfg_t &cfg)
		{
			cfg.rotation = 1; // 0 / 1:x / 2:y / 3:x+y
		}
	},
	{"rotation-y", [](channel_base_cfg_t &cfg)
		{
			cfg.rotation = 2;
		}
	},
	{"rotation-xy", [](channel_base_cfg_t &cfg)
		{
			cfg.rotation = 3;
		}
	},
	{"up-scaling", [](channel_base_cfg_t &cfg)
		{
			cfg.up_scaling_enable = 1;
			cfg.crop_width = cfg.width / 4;
			cfg.crop_height = cfg.height / 4;
			cfg.dst_width /= 2;
			cfg.dst_height /= 2;
		}
	},
	{"argb-endian", [](channel_base_cfg_t &cfg)
		{
			cfg.argb_endian_sel = 1;
		}
	},
	{"rgb565-convert", [](channel_base_cfg_t &cfg)
		{
			cfg.rgb565_convert_sel = 1;
		}
	},
};

static
std::map<std::string, std::function<void (output_cfg_t &)>> output_cfg_modifiers = {
	{"contrast", [](output_cfg_t &cfg)
		{
			cfg.ppcon1.con_en = 1;
			cfg.ppcon1.contrast = 1;
			cfg.ppcon2.off_contrast = 100;
		}
	},
	{"bright", [](output_cfg_t &cfg)
		{
			cfg.ppcon1.bright_en = 1;
			cfg.ppcon2.off_bright = 100;
		}
	},
	{"sat", [](output_cfg_t &cfg)
		{
			cfg.ppcon1.sat_en = 1;
			cfg.ppcon2.saturation = 100;
		}
	},
	{"hue", [](output_cfg_t &cfg)
		{
			cfg.ppcon1.hue_en = 1;
			cfg.ppcon1.theta_sign = 1;
			cfg.ppcon2.theta_abs = 100;
		}
	},
	{"dithering", [](output_cfg_t &cfg)
		{
			cfg.ppcon1.dithering_en = 1;
			cfg.ppcon1.dithering_flag = 1;
		}
	},
	{"gamma", [](output_cfg_t &cfg)
		{
			cfg.ppcon1.gamma_en = 1;
			cfg.ppcon2.gamma_value = 0.5f;
		}
	},
	{"bt601-709", [](output_cfg_t &cfg)
		{
			cfg.bt601_709_sel = 1;
		}
	},
};

static
std::map<std::string, std::function<void (uint32_t disp_id)>> cfg_api_calls = {
	{"layer_on", [](uint32_t disp_id)
		{
			EXPECT_EQ(hb_disp_layer_on_id(1, disp_id), 0);
		}
	},
	{"layer_off", [](uint32_t disp_id)
		{
			EXPECT_EQ(hb_disp_layer_off_id(0, disp_id), 0);
		}
	},
	{"set_layer", [](uint32_t disp_id)
		{
			channel_base_cfg_t chn_cfg;
			EXPECT_EQ(hb_disp_set_layer_cfg_id(0, 1920, 1080/2, 0, 100, disp_id), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(0, &chn_cfg, disp_id), 0);
			EXPECT_EQ(chn_cfg.width, 1920u);
			EXPECT_EQ(chn_cfg.height, 540u);
			EXPECT_EQ(chn_cfg.xposition, 0u);
			EXPECT_EQ(chn_cfg.yposition, 100u);
		}
	},
	{"set_timing", [](uint32_t disp_id)
		{
			uint32_t hbp = 822;
			uint32_t hfp = 1000;
			uint32_t hs = 5;
			uint32_t vbp = 31;
			uint32_t vfp = 205;
			uint32_t vs = 5;
			uint32_t vfp_cnt = 0;
			uint32_t pix_rate = 148500;
			output_cfg_t out_cfg;
			disp_timing_t user_timing = {
				hbp, hfp, hs, vbp, vfp, vs, vfp_cnt, pix_rate,
			};
			EXPECT_EQ(hb_disp_set_timing_id(&user_timing, disp_id), 0);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&out_cfg, disp_id), 0);
			EXPECT_EQ(out_cfg.timing.hbp, hbp);
			EXPECT_EQ(out_cfg.timing.hfp, hfp);
			EXPECT_EQ(out_cfg.timing.hs, hs);
			EXPECT_EQ(out_cfg.timing.vbp, vbp);
			EXPECT_EQ(out_cfg.timing.vfp, vfp);
			EXPECT_EQ(out_cfg.timing.vs, vs);
			EXPECT_EQ(out_cfg.timing.pix_rate, pix_rate);

		}
	},
	{"get_gamma", [](uint32_t disp_id)
		{
			float32_t gamma = 0.5f;
			EXPECT_EQ(hb_disp_get_gamma_cfg_id(&gamma, disp_id), 0);
			EXPECT_EQ(gamma, 0.6f);
		}
	},
	{"set_gamma", [](uint32_t disp_id)
		{
			output_cfg_t out_cfg;
			float32_t gamma = 0.5f;
			EXPECT_EQ(hb_disp_set_gamma_cfg_id(gamma, disp_id), 0);
			EXPECT_EQ(hb_disp_get_output_cfg_id(&out_cfg, disp_id), 0);
			EXPECT_EQ(out_cfg.ppcon2.gamma_value, gamma);
		}
	},
	{"get_upscaling", [](uint32_t disp_id)
		{
			upscaling_cfg_t upscaling_cfg;
			upscaling_cfg.layer_no = 0;
			EXPECT_EQ(hb_disp_get_upscaling_cfg_id(&upscaling_cfg, disp_id), 0);
			EXPECT_EQ(upscaling_cfg.enable, 1u);
			EXPECT_EQ(upscaling_cfg.layer_no, 0u);
			EXPECT_EQ(upscaling_cfg.src_width, 480u);
			EXPECT_EQ(upscaling_cfg.src_height, 270u);
			EXPECT_EQ(upscaling_cfg.tgt_width, 960u);
			EXPECT_EQ(upscaling_cfg.tgt_height, 540u);
		}
	},
	{"set_upscaling", [](uint32_t disp_id)
		{
			upscaling_cfg_t upscaling_cfg;
			channel_base_cfg_t chn_cfg;

			EXPECT_EQ(hb_disp_get_channel_cfg_id(0, &chn_cfg, disp_id), 0);
			upscaling_cfg.layer_no = 0;
			upscaling_cfg.enable = 1;
			upscaling_cfg.src_width = chn_cfg.crop_width / 2;
			upscaling_cfg.src_height = chn_cfg.crop_height / 2;
			upscaling_cfg.tgt_width = chn_cfg.crop_width;
			upscaling_cfg.tgt_height = chn_cfg.crop_height;

			EXPECT_EQ(hb_disp_set_upscaling_cfg_id(&upscaling_cfg, disp_id), 0);
			EXPECT_EQ(hb_disp_get_channel_cfg_id(0, &chn_cfg, disp_id), 0);
			EXPECT_EQ(upscaling_cfg.src_width, chn_cfg.crop_width);
			EXPECT_EQ(upscaling_cfg.src_height, chn_cfg.crop_height);
			EXPECT_EQ(upscaling_cfg.tgt_width, chn_cfg.dst_width);
			EXPECT_EQ(upscaling_cfg.tgt_height, chn_cfg.dst_height);
		}
	},
	{"out_upscale", [](uint32_t disp_id)
		{
			channel_base_cfg_t chn_cfg;
			int32_t i = 0;
			EXPECT_EQ(hb_disp_out_upscale_id(480, 270, 960, 540, disp_id), 0);
			for (i = 0; i < IDU_ICHN_NUM; i++) {
				if (i == (int32_t)IDU_ICHN3 || i == (int32_t)IDU_ICHN4) { // skip rgb channel
					continue;
				}
				EXPECT_EQ(hb_disp_get_channel_cfg_id(i, &chn_cfg, disp_id), 0);
				EXPECT_EQ(chn_cfg.crop_width, 480u);
				EXPECT_EQ(chn_cfg.crop_height, 270u);
				EXPECT_EQ(chn_cfg.dst_width, 960u);
				EXPECT_EQ(chn_cfg.dst_height, 540u);
			}

		}
	},
};

static void precheck_extra_str(std::string &extra_str)
{
	if (extra_str == "?") {
		extra_str = "";
	}
	static bool tips_flag = true;
	if (tips_flag && !extra_str.empty()
		&& !channel_base_cfg_modifiers.count(extra_str)
		&& !output_cfg_modifiers.count(extra_str)
		&& !cfg_api_calls.count(extra_str)) {
		tips_flag = false;
		printf("unsupport extra_str: %s, support list:\n", extra_str.c_str());
		printf("channel_base_cfg_modifiers:\n");
		for (auto &item : channel_base_cfg_modifiers) {
			printf("\t%s\n", item.first.c_str());
		}
		printf("output_cfg_modifiers:\n");
		for (auto &item : output_cfg_modifiers) {
			printf("\t%s\n", item.first.c_str());
		}
		printf("cfg_api_calls:\n");
		for (auto &item : cfg_api_calls) {
			printf("\t%s\n", item.first.c_str());
		}
	}
}

void* idu_ex_work_func(void *data)
{
	channel_base_cfg_t ichn_cfg[IDU_ICHN_NUM] = {0, };
	channel_base_cfg_t ichn_cfg_origin[IDU_ICHN_NUM] = {0, };
	output_cfg_t output_cfg = {0};
	hbn_vnode_image_t img[IDU_ICHN_NUM] = {0, };
	hb_mem_graphic_buf_t out_buf = { 0 };
	uint32_t i, k;
	uint32_t crc = 0, crc_err = 0, crc_cnt = 0;
	uint32_t bpp, stride, vstride;
	disp_test_params_t *param = (disp_test_params_t *)data;
	int32_t ret = 0;
	char name[400];
	struct timespec now, get, rel;
	auto &extra_str = param->extra_str;
	auto channel_cfg_modifier = [&](int i) {
		if (extra_str.empty()) {
			extra_str = "crop";
		}
		if (channel_base_cfg_modifiers.count(extra_str)) {
			ichn_cfg[i] = ichn_cfg_origin[i];
			channel_base_cfg_modifiers[extra_str](ichn_cfg[i]);
		}
	};
	precheck_extra_str(extra_str);

	for (i = 0; i < IDU_ICHN_NUM; i++) {
		memset(&ichn_cfg[i], 0, sizeof(channel_base_cfg_t));
		ret = hb_disp_get_channel_cfg_id(i, &ichn_cfg[i], param->idu_id);
		if (ret) {
			param->ret = ret;
			disp_gtest_err("failed to get channel%d config[%d]", i, ret);
			return NULL;
		}
		ichn_cfg_origin[i] = ichn_cfg[i]; // backup

		bpp = hbmem_format_to_bpp(ichn_cfg[i].format);
		stride = bpp * ichn_cfg[i].width;
		vstride = ichn_cfg[i].height;
		ret = hbn_alloc_graphic_buffer(&img[i], ichn_cfg[i].width, ichn_cfg[i].height, 0, ichn_cfg[i].format);
		if (ret) {
			param->ret = ret;
			disp_gtest_err("failed to alloc channel%d input buffer[%d]", i, ret);
			return NULL;
		}

		ret = hb_disp_check_video_bufaddr_valid_id(stride * vstride, i, param->idu_id);
		if (ret) {
			param->ret = ret;
			disp_gtest_err("failed to check channel%d buffer vaild[%d]", i, ret);
			goto err_ex;
		}

		if (param->set_pattern == 0) {
			config_to_file(param->pattern, ichn_cfg[i].format, ichn_cfg[i].width, ichn_cfg[i].height);
			disp_gtest_dbg("Use pattern:%s", param->pattern);
			read_pattern_file(param->pattern, &img[i].buffer);
		} else {
			read_pattern_file(param->pattern, &img[i].buffer);
			disp_gtest_dbg("Use set pattern:%s", param->pattern);
		}
	}

	ret = hb_disp_get_output_cfg_id(&output_cfg, param->idu_id);
	if (ret) {
		param->ret = ret;
		disp_gtest_err("failed to get idu%d output config[%d]", param->idu_id, ret);
		goto err_ex;
	}

	if (output_cfg_modifiers.count(extra_str)) {
		output_cfg_t output_cfg_new = output_cfg;
		output_cfg_modifiers[extra_str](output_cfg_new);
		hb_disp_set_output_cfg_id(&output_cfg_new, param->idu_id);
	}

	if ((output_cfg.csi_tx_cfg.enable || output_cfg.dsi_cfg.enable) && !output_cfg.wb_cfg.enable) {
		ret = hb_disp_start_id(param->idu_id);
		if (ret) {
			param->ret = ret;
			disp_gtest_err("failed to start idu%d [%d]", param->idu_id, ret);
			goto err_ex;
		}
		for ( k = 0; k < param->loop_cnt; k++) {
			disp_gtest_dbg("[L%d]try wait vsync", k);
			for (i = 0; i < IDU_ICHN_NUM; i++){
				if (ichn_cfg[i].enable != 1) {
					continue;
				}
				ret = hb_disp_set_video_bufaddr_id(param->idu_id, i, img[i].buffer.virt_addr[0], img[i].buffer.virt_addr[1]);
				if (ret) {
					param->ret = ret;
					disp_gtest_err("failed to set channel%d buffer[%d]", i, ret);
					goto err_ex;
				}
				channel_cfg_modifier(i);
				ret = hb_disp_set_channel_cfg_id(i, &ichn_cfg[i], param->idu_id);
				if (ret) {
					param->ret = ret;
					disp_gtest_err("failed to dynamic set idu%d roi [%d]", param->idu_id, ret);
					goto err_ex;
				}
			}

			ret = hb_disp_get_disp_done_sync_id(param->idu_id, 1);
			if (ret) {
				param->ret = ret;
				disp_gtest_err("failed to wait idu%d vsync [%d]", param->idu_id, ret);
				goto err_ex;
			}
		}
	}

	if (output_cfg.wb_cfg.enable) {
		for ( k = 0; k < param->loop_cnt; k++) {
			if (k == 0) {
				ret = hb_disp_start_id(param->idu_id);
				if (ret) {
					param->ret = ret;
					disp_gtest_err("failed to start idu%d [%d]", param->idu_id, ret);
					goto err_ex;
				}
			}

			for (i = 0; i < IDU_ICHN_NUM; i++){
				if (ichn_cfg[i].enable != 1) {
					continue;
				}
				ret = hb_disp_set_video_bufaddr_id(param->idu_id, i, img[i].buffer.virt_addr[0], img[i].buffer.virt_addr[1]);
				if (ret) {
					param->ret = ret;
					disp_gtest_err("failed to set channel%d buffer[%d]", i, ret);
					goto err_ex;
				}

				channel_cfg_modifier(i);
				ret = hb_disp_set_channel_cfg_id(i, &ichn_cfg[i], param->idu_id);
				if (ret) {
					param->ret = ret;
					disp_gtest_err("failed to dynamic set idu%d roi [%d]", param->idu_id, ret);
					goto err_ex;
				}
			}

			if (cfg_api_calls.count(extra_str)) {
				cfg_api_calls[extra_str](param->idu_id);
				if ("layer_on" == extra_str) {
					int i = 1; // layer_id
					ret = hb_disp_set_video_bufaddr_id(param->idu_id, i, img[i].buffer.virt_addr[0], img[i].buffer.virt_addr[1]);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to set channel%d buffer[%d]", i, ret);
						goto err_ex;
					}
				}
			}

			if (output_cfg.oneshot_en) {
				ret = hb_disp_start_id(param->idu_id);
				if (ret) {
					param->ret = ret;
					disp_gtest_err("failed to start idu%d [%d]", param->idu_id, ret);
					goto err_ex;
				}
				ret = hb_disp_set_disp_oneshot_trigger_id(param->idu_id);
				if (ret) {
					param->ret = ret;
					disp_gtest_err("failed to set idu%d oneshot[%d]", i, ret);
					goto err_ex;
				}
			} else if (k == 0) {
				for (int l = 0; l < 2; l++) { // skip frame 0/1
					ret = hb_disp_get_capture_buf_id(param->idu_id, 30000, &out_buf);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to get idu%d output buffer[%d]", param->idu_id, ret);
						goto err_ex;
					}
					ret = hb_disp_release_capture_buf_id(param->idu_id, &out_buf);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to release idu%d output buffer[%d]", param->idu_id, ret);
						goto err_ex;
					}
				}
			}

			disp_gtest_dbg("[L%d]try get capture buffer", k);
			ret = hb_disp_get_capture_buf_id(param->idu_id, 30000, &out_buf);
			if (ret) {
				param->ret = ret;
				disp_gtest_err("failed to get idu%d output buffer[%d]", param->idu_id, ret);
				goto err_ex;
			}
			clock_gettime(CLOCK_MONOTONIC, &get);

			if (param->dump) {
				clock_gettime(CLOCK_MONOTONIC, &now);
				snprintf(name, sizeof(name), "./idu%d_ex_loop%d.bin", param->idu_id, k%10);
				disp_save_file(name, out_buf.virt_addr, out_buf.size, out_buf.plane_cnt);
				param->dump--;
			}

			if (param->check_crc) {
				hb_disp_get_display_capture_crc_id(param->idu_id, &crc);
				if (k == 0) {
					if (crc == param->golden_crc[0]) {
						crc_cnt = 0;
					} else if (crc == param->golden_crc[1]) {
						crc_cnt = 1;
					}
				}
				EXPECT_EQ(crc, param->golden_crc[crc_cnt%2]);
				if (crc != param->golden_crc[crc_cnt%2]) {
					disp_gtest_err("Compare output CRC failed [%x] expect[%x or %x]",
						crc, param->golden_crc[0], param->golden_crc[1]);
					crc_err++;
					if (crc == param->golden_crc[(crc_cnt+1)%2]) {
						crc_cnt++;
					}

					snprintf(name, sizeof(name), "/userdata/idu%d_crcerr_f%d_%s.bin", param->idu_id, k, &vnode_cfg[50]);
					disp_save_file(name, out_buf.virt_addr, out_buf.size, out_buf.plane_cnt);
				}

				crc_cnt++;
			}

			if (param->check_md5) {
				int size = 0;
				for (int j = 0; j < out_buf.plane_cnt; j++) {
					size += out_buf.size[j];
				}
				EXPECT_EQ(disp_compare_md5_v3(out_buf.virt_addr[0], size, param->md5), 0);
				ret = disp_compare_md5_v2(name, param->md5);
				if (ret) {
					param->ret = ret;
					disp_gtest_err("Compare output[%s] md5 failed[%d]", name, ret);
					goto err_ex;
				}
			}

			clock_gettime(CLOCK_MONOTONIC, &rel);
			disp_gtest_dbg("[L%d]try release capture buffer, hold time %ldus", k,
						(rel.tv_sec*1000000 + rel.tv_nsec/1000)
						- (get.tv_sec*1000000 + get.tv_nsec/1000));
			ret = hb_disp_release_capture_buf_id(param->idu_id, &out_buf);
			if (ret) {
				param->ret = ret;
				disp_gtest_err("failed to release idu%d output buffer[%d]", param->idu_id, ret);
				goto err_ex;
			}
		}
	}

	ret = hb_disp_stop_id(param->idu_id);
	if (ret) {
		param->ret = ret;
		disp_gtest_err("failed to stop idu%d [%d]", param->idu_id, ret);
		goto err_ex;
	}
err_ex:
	for (i = 0; i < IDU_ICHN_NUM; i++) {
		hb_mem_invalidate_buf_with_vaddr((uint64_t)img[i].buffer.virt_addr[0], img[i].buffer.size[0]);
		hb_mem_free_buf_with_vaddr((uint64_t)img[i].buffer.virt_addr[0]);
	}

	return NULL;
}

TEST_F(DispVnodeFuncTest, plane_cfg_ex)
{
	disp_gtest_dbg("------- Test case DispVnodeFuncTest plane_cfg_ex -----");
	disp_test_params_t params[MAX_DISP_NUM] = { 0, };
	int32_t ret;
	uint32_t i;

	hb_mem_module_open();
	for (i = 0; i < MAX_DISP_NUM; i++) {
		if ((idu_idx & (i + 1))) {
			check_display_test_params(&params[i]);
			params[i].idu_id = i;
			disp_gtest_dbg("------- IDU%d config %s -----", i, params[i].vnode_cfg);
			EXPECT_EQ(hb_disp_init_dev_cfg(i, params[i].vnode_cfg), 0);
		}
	}

	for (i = 0; i < MAX_DISP_NUM; i++) {
		if (!(idu_idx & (i + 1))) {
			continue;
		}
		ret = pthread_create(&params[i].thread_id, NULL, idu_ex_work_func,
					(void *)(&params[i]));
		EXPECT_EQ(ret, 0);
	}

	for (i = 0; i < MAX_DISP_NUM; i++) {
		if (!(idu_idx & (i + 1))) {
			continue;
		}
		pthread_join(params[i].thread_id, NULL);
		EXPECT_EQ(params[i].ret, 0);
		EXPECT_EQ(hb_disp_close_id(params[i].idu_id), 0);
	}
}

void* idu_feedback_work_func(void *data)
{
	channel_base_cfg_t ichn_cfg[IDU_ICHN_NUM] = {0, };
	output_cfg_t output_cfg = {0};
	hbn_vnode_image_t img[IDU_ICHN_NUM] = {0, };
	hb_mem_graphic_buf_t out_buf = { 0 };
	uint32_t i, k, size = 0, md5_err = 0, crc_err = 0, crc_cnt = 0;
	uint32_t crc = 0;
	uint32_t bpp, stride, vstride;
	disp_test_params_t *param = (disp_test_params_t *)data;
	int32_t ret = 0, j, disp_done = 0;
	char name[300];
	struct timespec now, get, rel;
	uint64_t now_us = 0;

	for (i = 0; i < IDU_ICHN_NUM; i++) {
		memset(&ichn_cfg[i], 0, sizeof(channel_base_cfg_t));
		ret = hb_disp_get_channel_cfg_id(i, &ichn_cfg[i], param->idu_id);
		if (ret) {
			param->ret = ret;
			disp_gtest_err("failed to get channel%d config[%d]", i, ret);
			return NULL;
		}
		if (ichn_cfg[i].enable != 1) {
			continue;
		}
		bpp = hbmem_format_to_bpp(ichn_cfg[i].format);
		stride = bpp * ichn_cfg[i].width;
		vstride = ichn_cfg[i].height;
		ret = hbn_alloc_graphic_buffer(&img[i], ichn_cfg[i].width, ichn_cfg[i].height, 0, ichn_cfg[i].format);
		if (ret) {
			param->ret = ret;
			disp_gtest_err("failed to alloc channel%d input buffer[%d]", i, ret);
			goto err_feedback_idu;
		}

		ret = hb_disp_check_video_bufaddr_valid_id(stride * vstride, i, param->idu_id);
		if (ret) {
			param->ret = ret;
			disp_gtest_err("failed to check channel%d buffer vaild[%d]", i, ret);
			goto err_feedback_idu;
		}

		if (param->set_pattern == 0) {
			config_to_file(param->pattern, ichn_cfg[i].format, ichn_cfg[i].width, ichn_cfg[i].height);
			disp_gtest_dbg("Use pattern:%s", param->pattern);
			read_pattern_file(param->pattern, &img[i].buffer);
		} else {
			read_pattern_file(param->pattern, &img[i].buffer);
			disp_gtest_dbg("Use set pattern:%s", param->pattern);
		}
	}

	disp_gtest_dbg("[Step 1] Get output cfg");
	ret = hb_disp_get_output_cfg_id(&output_cfg, param->idu_id);
	if (ret) {
		param->ret = ret;
		disp_gtest_err("failed to get idu%d output config[%d]", param->idu_id, ret);
		goto err_feedback_idu;
	}

	if ((output_cfg.csi_tx_cfg.enable || output_cfg.dsi_cfg.enable) && !output_cfg.wb_cfg.enable) {
		if (output_cfg.enable) {
			for ( k = 0; k < param->loop_cnt; k++) {
				for (i = 0; i < IDU_ICHN_NUM; i++){
					if (ichn_cfg[i].enable != 1) {
						continue;
					}
					ret = hb_disp_set_video_bufaddr_id(param->idu_id, i, img[i].buffer.virt_addr[0], img[i].buffer.virt_addr[1]);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to set channel%d buffer[%d]", i, ret);
						goto err_feedback_idu;
					}
				}

				if (k == 0) {
					ret = hb_disp_start_id(param->idu_id);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to start idu%d [%d]", param->idu_id, ret);
						goto err_feedback_idu;
					}
				}

				if (output_cfg.oneshot_en) {
					ret = hb_disp_set_disp_oneshot_trigger_id(param->idu_id);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to set idu%d oneshot[%d]", i, ret);
						goto err_feedback_idu;
					}
					do {
						disp_done = hb_disp_get_display_done_id(param->idu_id);
					}while (disp_done == 0);

					if (disp_done < 0) {
						param->ret = disp_done;
						disp_gtest_err("failed to get idu%d oneshot done[%d]", param->idu_id, disp_done);
						goto err_feedback_idu;
					} else {
						disp_gtest_dbg("get idu%d oneshot done[%d]", param->idu_id, disp_done);
					}

				} else {
					disp_gtest_dbg("[L%d]try wait vsync", k);
					ret = hb_disp_get_disp_done_sync_id(param->idu_id, 1);
					disp_gtest_dbg("[L%d]success get vsync", k);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to wait idu%d vsync [%d]", param->idu_id, ret);
						goto err_feedback_idu;
					}
				}
			}
		} else {
			ret = hb_disp_start_id(param->idu_id);
			if (ret) {
				param->ret = ret;
				disp_gtest_err("failed to start idu%d [%d]", param->idu_id, ret);
				goto err_feedback_idu;
			}
			usleep(param->loop_cnt*1000);
		}
	}

	if (output_cfg.wb_cfg.enable) {
		for ( k = 0; k < param->loop_cnt; k++) {
			for (i = 0; i < IDU_ICHN_NUM; i++){
				if (ichn_cfg[i].enable != 1) {
					continue;
				}
				disp_gtest_dbg("[Step 3] Set Layer%d read addr", i);
				ret = hb_disp_set_video_bufaddr_id(param->idu_id, i, img[i].buffer.virt_addr[0], img[i].buffer.virt_addr[1]);
				if (ret) {
					param->ret = ret;
					disp_gtest_err("failed to set channel%d buffer[%d]", i, ret);
					goto err_feedback_idu;
				}
			}

			if (k == 0) {
				ret = hb_disp_start_id(param->idu_id);
				if (ret) {
					param->ret = ret;
					disp_gtest_err("failed to start idu%d [%d]", param->idu_id, ret);
					goto err_feedback_idu;
				}

				if (!output_cfg.oneshot_en) {
					ret = hb_disp_get_capture_buf_id(param->idu_id, 30000, &out_buf);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to get idu%d output buffer[%d]", param->idu_id, ret);
						goto err_feedback_idu;
					}
					ret = hb_disp_release_capture_buf_id(param->idu_id, &out_buf);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to release idu%d output buffer[%d]", param->idu_id, ret);
						goto err_feedback_idu;
					}
				}
			}

			if (output_cfg.oneshot_en) {
				ret = hb_disp_set_disp_oneshot_trigger_id(param->idu_id);
				if (ret) {
					param->ret = ret;
					disp_gtest_err("failed to set idu%d oneshot[%d]", i, ret);
					goto err_feedback_idu;
				}
			}

			disp_gtest_dbg("[L%d]try get capture buffer", k);
			ret = hb_disp_get_capture_buf_id(param->idu_id, 30000, &out_buf);
			if (ret) {
				param->ret = ret;
				disp_gtest_err("failed to get idu%d output buffer[%d]", param->idu_id, ret);
				goto err_feedback_idu;
			}
			clock_gettime(CLOCK_MONOTONIC, &get);

			if (param->check_crc) {
				hb_disp_get_display_capture_crc_id(param->idu_id, &crc);
				if (k == 0) {
					if (crc == param->golden_crc[0]) {
						crc_cnt = 0;
					} else if (crc == param->golden_crc[1]) {
						crc_cnt = 1;
					}
				}
				if (crc != param->golden_crc[crc_cnt%2]) {
					disp_gtest_err("Compare output CRC failed [%x] expect[%x]",
						crc, param->golden_crc[crc_cnt%2]);
					crc_err++;
					if (crc == param->golden_crc[(crc_cnt+1)%2]) {
						crc_cnt++;
					}
					snprintf(name, sizeof(name), "/userdata/idu%d_crcerr_f%d_%s.bin", param->idu_id, k, &vnode_cfg[50]);
					disp_save_file(name, out_buf.virt_addr, out_buf.size, out_buf.plane_cnt);
				}

				crc_cnt++;
			}

			if (param->dump) {
				clock_gettime(CLOCK_MONOTONIC, &now);
				now_us = now.tv_sec*1000000 + now.tv_nsec/1000;
				snprintf(name, sizeof(name), "./idu%d_feedback_f%d_t%ld.bin", param->idu_id, k, now_us);
				disp_save_file(name, out_buf.virt_addr, out_buf.size, out_buf.plane_cnt);
				param->dump--;
			}

			if (param->check_md5) {
				size = 0;
				for (j = 0; j < out_buf.plane_cnt; j++) {
					size += out_buf.size[j];
				}
				ret = disp_compare_md5_v3(out_buf.virt_addr[0], size, param->md5);
				if (ret) {
					md5_err++;
					disp_gtest_err("Compare PIPE[%d] md5 failed[%d]", param->idu_id, ret);

					snprintf(name, sizeof(name), "/userdata/idu%d_md5err_f%d_%s.bin", param->idu_id, k, &vnode_cfg[50]);
					disp_save_file(name, out_buf.virt_addr, out_buf.size, out_buf.plane_cnt);
				}
			}

			clock_gettime(CLOCK_MONOTONIC, &rel);
			disp_gtest_dbg("[L%d]try release capture buffer, hold time %ldus", k,
						(rel.tv_sec*1000000 + rel.tv_nsec/1000)
						- (get.tv_sec*1000000 + get.tv_nsec/1000));
			ret = hb_disp_release_capture_buf_id(param->idu_id, &out_buf);
			if (ret) {
				param->ret = ret;
				disp_gtest_err("failed to release idu%d output buffer[%d]", param->idu_id, ret);
				goto err_feedback_idu;
			}

			if (k%100 == 0 && k != 0) {
				disp_gtest_err("PIPE[%d] Loop[%lld] MD5 FAILED[%d] CRC FAILED[%d]", param->idu_id, k, md5_err, crc_err);
			}
		}
		if (md5_err != 0) {
			param->ret = -1;
			disp_gtest_err("Loop[%d] md5 failed[%d]", param->loop_cnt, md5_err);
			goto err_feedback_idu;
		}

		if (crc_err != 0) {
			param->ret = -1;
			disp_gtest_err("Loop[%d] CRC failed[%d]", param->loop_cnt, crc_err);
			goto err_feedback_idu;
		}
	}

	ret = hb_disp_stop_id(param->idu_id);
	if (ret) {
		param->ret = ret;
		disp_gtest_err("failed to stop idu%d [%d]", param->idu_id, ret);
		goto err_feedback_idu;
	}

err_feedback_idu:
	for (i = 0; i < IDU_ICHN_NUM; i++) {
		if (ichn_cfg[i].enable != 1) {
			continue;
		}
		// hb_mem_invalidate_buf_with_vaddr((uint64_t)img[i].buffer.virt_addr[0], img[i].buffer.size[0]);
		hb_mem_free_buf_with_vaddr((uint64_t)img[i].buffer.virt_addr[0]);
	}

	return NULL;
}

static void intHandler(int32_t dummy)
{
	int32_t ret = 0;

	disp_gtest_dbg("signal %d\n", dummy);
	// TODO: do something here.

	camera_vflow_stop_all(camera_param);

	disp_gtest_dbg("hbn_camera_init_cfg(NULL) ...\n");
	hbn_camera_init_cfg(NULL);

	camera_vflow_destroy_all(camera_param);


	exit(ret);
}

TEST_F(DispVnodeFuncTest, feedback_idu)
{
	disp_gtest_dbg("------- Test case DispVnodeFuncTest feedback_idu -----");
	disp_test_params_t params[MAX_DISP_NUM] = { 0, 0};
	uint32_t i;
	int32_t ret = 0;

	hb_mem_module_open();

	// display test params check
	for (i = 0; i < MAX_DISP_NUM; i++) {
		if ((idu_idx & (i + 1))) {
			check_display_test_params(&params[i]);
			params[i].idu_id = i;
			disp_gtest_dbg("------- IDU%d config %s -----", i, params[i].vnode_cfg);
			EXPECT_EQ(hb_disp_init_dev_cfg(i, params[i].vnode_cfg), 0);
		}
	}

	// idu feedback thread
	for (i = 0; i < MAX_DISP_NUM; i++) {
		if (!(idu_idx & (i + 1))) {
			continue;
		}
		ret = pthread_create(&params[i].thread_id, NULL, idu_feedback_work_func,
					(void *)(&params[i]));
		EXPECT_EQ(ret, 0);
	}

	for (i = 0; i < MAX_DISP_NUM; i++) {
		if (!(idu_idx & (i + 1))) {
			continue;
		}
		pthread_join(params[i].thread_id, NULL);
		EXPECT_EQ(params[i].ret, 0);
		EXPECT_EQ(hb_disp_close_id(params[i].idu_id), 0);
	}
}



void* idu_feedback_loopback_work_func(void *data)
{
	channel_base_cfg_t ichn_cfg[IDU_ICHN_NUM] = {0, };
	output_cfg_t output_cfg = {0};
	hbn_vnode_image_t img[IDU_ICHN_NUM] = {0, };
	hb_mem_graphic_buf_t out_buf = { 0 };
	uint32_t i, size = 0, md5_err = 0, crc_err = 0, crc_cnt = 0, frame_cnt = 0;
	uint32_t crc = 0;
	uint32_t bpp, stride, vstride;
	disp_test_params_t *param = (disp_test_params_t *)data;
	int32_t ret = 0, j, disp_done = 0;
	char name[50];
	struct timespec now, get, rel;
	uint64_t now_us = 0;
	param->flow_end = 0;
	param->flow_ready = 0;
	for (i = 0; i < IDU_ICHN_NUM; i++) {
		memset(&ichn_cfg[i], 0, sizeof(channel_base_cfg_t));
		ret = hb_disp_get_channel_cfg_id(i, &ichn_cfg[i], param->idu_id);
		if (ret) {
			param->ret = ret;
			disp_gtest_err("failed to get channel%d config[%d]", i, ret);
			return NULL;
		}
		if (ichn_cfg[i].enable != 1) {
			continue;
		}
		bpp = hbmem_format_to_bpp(ichn_cfg[i].format);
		stride = bpp * ichn_cfg[i].width;
		vstride = ichn_cfg[i].height;
		ret = hbn_alloc_graphic_buffer(&img[i], ichn_cfg[i].width, ichn_cfg[i].height, 0, ichn_cfg[i].format);
		if (ret) {
			param->ret = ret;
			disp_gtest_err("failed to alloc channel%d input buffer[%d]", i, ret);
			goto err_idu_loopback;
		}

		ret = hb_disp_check_video_bufaddr_valid_id(stride * vstride, i, param->idu_id);
		if (ret) {
			param->ret = ret;
			disp_gtest_err("failed to check channel%d buffer vaild[%d]", i, ret);
			goto err_idu_loopback;
		}

		if (param->set_pattern == 0) {
			config_to_file(param->pattern, ichn_cfg[i].format, ichn_cfg[i].width, ichn_cfg[i].height);
			disp_gtest_dbg("Use pattern:%s", param->pattern);
			read_pattern_file(param->pattern, &img[i].buffer);
		} else {
			read_pattern_file(param->pattern, &img[i].buffer);
			disp_gtest_dbg("Use set pattern:%s", param->pattern);
		}
	}

	disp_gtest_dbg("[Step 1] Get output cfg");
	ret = hb_disp_get_output_cfg_id(&output_cfg, param->idu_id);
	if (ret) {
		param->ret = ret;
		disp_gtest_err("failed to get idu%d output config[%d]", param->idu_id, ret);
		goto err_idu_loopback;
	}

	if ((output_cfg.csi_tx_cfg.enable || output_cfg.dsi_cfg.enable)) {
		if (output_cfg.enable) {
			while(param->flow_end == 0) {
				for (i = 0; i < IDU_ICHN_NUM; i++){
					if (ichn_cfg[i].enable != 1) {
						continue;
					}
					ret = hb_disp_set_video_bufaddr_id(param->idu_id, i, img[i].buffer.virt_addr[0], img[i].buffer.virt_addr[1]);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to set channel%d buffer[%d]", i, ret);
						goto err_idu_loopback;
					}
				}

				if (frame_cnt == 0) {
					ret = hb_disp_start_id(param->idu_id);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to start idu%d [%d]\n", param->idu_id, ret);
						goto err_idu_loopback;
					}
				}

				if (output_cfg.wb_cfg.enable) {
					disp_gtest_dbg("[L%d]try get capture buffer", frame_cnt);
					ret = hb_disp_get_capture_buf_id(param->idu_id, 30000, &out_buf);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to get idu%d output buffer[%d]", param->idu_id, ret);
						goto err_idu_loopback;
					}
					clock_gettime(CLOCK_MONOTONIC, &get);

					if (param->check_crc) {
						hb_disp_get_display_capture_crc_id(param->idu_id, &crc);
						if (frame_cnt == 0) {
							if (crc == param->golden_crc[0]) {
								crc_cnt = 0;
							} else if (crc == param->golden_crc[1]) {
								crc_cnt = 1;
							}
						}
						if (crc != param->golden_crc[crc_cnt%2]) {
							disp_gtest_err("Compare output CRC failed [%x] expect[%x]",
								crc, param->golden_crc[crc_cnt%2]);
							crc_err++;
							if (crc == param->golden_crc[(crc_cnt+1)%2]) {
								crc_cnt++;
							}
						}

						crc_cnt++;
					}

					if (param->dump) {
						clock_gettime(CLOCK_MONOTONIC, &now);
						now_us = now.tv_sec*1000000 + now.tv_nsec/1000;
						snprintf(name, sizeof(name), "./idu%d_feedback_f%d_t%ld.bin", param->idu_id, frame_cnt, now_us);
						disp_save_file(name, out_buf.virt_addr, out_buf.size, out_buf.plane_cnt);
						param->dump--;
					}

					if (param->check_md5) {
						size = 0;
						for (j = 0; j < out_buf.plane_cnt; j++) {
							size += out_buf.size[j];
						}
						ret = disp_compare_md5_v3(out_buf.virt_addr[0], size, param->md5);
						if (ret) {
							md5_err++;
							disp_gtest_err("Compare output[%s] md5 failed[%d]", name, ret);
						}
					}

					clock_gettime(CLOCK_MONOTONIC, &rel);
					disp_gtest_dbg("[L%d]try release capture buffer, hold time %ldus", frame_cnt,
								(rel.tv_sec*1000000 + rel.tv_nsec/1000)
								- (get.tv_sec*1000000 + get.tv_nsec/1000));
					ret = hb_disp_release_capture_buf_id(param->idu_id, &out_buf);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to release idu%d output buffer[%d]", param->idu_id, ret);
						goto err_idu_loopback;
					}

					if (frame_cnt%100 == 0) {
						disp_gtest_err("PIPE[%d] Loop[%lld] MD5 FAILED[%d] CRC FAILED[%d]", param->idu_id, frame_cnt, md5_err, crc_err);
					}

				} else {
					if (output_cfg.oneshot_en) {
						ret = hb_disp_set_disp_oneshot_trigger_id(param->idu_id);
						if (ret) {
							param->ret = ret;
							disp_gtest_err("failed to set idu%d oneshot[%d]\n", i, ret);
							goto err_idu_loopback;
						}
						do {
							disp_done = hb_disp_get_display_done_id(param->idu_id);
						}while (disp_done == 0);

						if (disp_done < 0) {
							param->ret = disp_done;
							disp_gtest_err("failed to get idu%d oneshot done[%d]\n", param->idu_id, disp_done);
							goto err_idu_loopback;
						}
						param->flow_ready = 1;
						disp_gtest_dbg("get idu%d oneshot done[%d]\n", param->idu_id, disp_done);
					} else {
						ret = hb_disp_get_disp_done_sync_id(param->idu_id, 1);
						if (ret) {
							param->ret = ret;
							disp_gtest_err("failed to wait idu%d vsync [%d]\n", param->idu_id, ret);
							goto err_idu_loopback;
						}
						param->flow_ready = 1;	//wait for dphy start
					}
				}
				frame_cnt ++;
			}

			if (md5_err != 0) {
				param->ret = -1;
				disp_gtest_err("Loop[%d] md5 failed[%d]", param->loop_cnt, md5_err);
				goto err_idu_loopback;
			}

			if (crc_err != 0) {
				param->ret = -1;
				disp_gtest_err("Loop[%d] CRC failed[%d]", param->loop_cnt, crc_err);
				goto err_idu_loopback;
			}


		} else {
			ret = hb_disp_start_id(param->idu_id);
			if (ret) {
				param->ret = ret;
				disp_gtest_err("failed to start idu%d [%d]", param->idu_id, ret);
				goto err_idu_loopback;
			}
			do {
				usleep(1000);
			} while (param->flow_end == 0);
		}
	} else {

		disp_gtest_err("loopback case should't disable csi or dsi");
	}

	ret = hb_disp_stop_id(param->idu_id);
	if (ret) {
		param->ret = ret;
		disp_gtest_err("failed to stop idu%d [%d]", param->idu_id, ret);
		goto err_idu_loopback;
	}

err_idu_loopback:
	for (i = 0; i < IDU_ICHN_NUM; i++) {
		if (ichn_cfg[i].enable != 1) {
			continue;
		}
		// hb_mem_invalidate_buf_with_vaddr((uint64_t)img[i].buffer.virt_addr[0], img[i].buffer.size[0]);
		hb_mem_free_buf_with_vaddr((uint64_t)img[i].buffer.virt_addr[0]);
	}

	return NULL;
}

TEST_F(DispVnodeFuncTest, feedback_idu_loopback_rx)
{
	disp_gtest_dbg("------- Test case DispVnodeFuncTest feedback_idu -----");
	disp_test_params_t params[MAX_DISP_NUM] = {0, 0};
	int32_t ret;
	uint32_t i;

	hb_mem_module_open();

	// display test params check
	for (i = 0; i < MAX_DISP_NUM; i++) {
		camera_param->param[i] = NULL;
		if ((idu_idx & (i + 1))) {
			check_display_test_params(&params[i]);
			params[i].idu_id = i;
			params[i].ret = 0;
			disp_gtest_dbg("------- IDU%d config %s -----", i, params[i].vnode_cfg);
			ASSERT_EQ(hb_disp_init_dev_cfg(i, params[i].vnode_cfg), 0);
			camera_param->param[i] = &params[i];
		}
	}

	// initialize camera and vlow for loopback
	if (loop_back) {
		ret = camera_vflow_init_all(camera_param);
		if (ret < 0) {
			disp_gtest_err("vflow_init_all() error %d\n", ret);
			EXPECT_EQ(ret, 0);
		}
		camera_loopback_start(camera_param);
		ASSERT_EQ(0, camera_param->ret);

	}

	// idu feedback thread
	for (i = 0; i < MAX_DISP_NUM; i++) {
		if (!(idu_idx & (i + 1))) {
			continue;
		}
		ret = pthread_create(&params[i].thread_id, NULL, idu_feedback_loopback_work_func,
					(void *)(&params[i]));
		EXPECT_EQ(ret, 0);
	}

	if (loop_back) {
		signal(SIGINT, intHandler);

		while (((params[0].flow_end == 0) && (camera_param->param[0] != NULL)) ||
			((params[1].flow_end == 0) && (camera_param->param[1] != NULL))) {
			usleep(100000);
		}
	}


	if (loop_back) {
		pthread_join(camera_param->camera_start_thread_id, NULL);
		EXPECT_EQ(camera_param->ret, 0);
		for (i = 0; i < MAX_DISP_NUM; i++) {
			if (camera_param->param[i] == NULL) {
				continue;
			}
			pthread_join(camera_param->param[i]->loop_thread_id, NULL);
			EXPECT_EQ(camera_param->param[i]->ret, 0);
		}
		camera_vflow_stop_all(camera_param);
		hbn_camera_init_cfg(NULL);
		camera_vflow_destroy_all(camera_param);
	}

	for (i = 0; i < MAX_DISP_NUM; i++) {
		if (!(idu_idx & (i + 1))) {
			continue;
		}
		pthread_join(params[i].thread_id, NULL);
		EXPECT_EQ(params[i].ret, 0);
		EXPECT_EQ(hb_disp_close_id(params[i].idu_id), 0);
	}
}

TEST_F(DispVnodeFuncTest, idu_func_all_api)
{
	// hooks
	auto hook_before_set_output_cfg = [](
		int id, disp_test_params_t *param, const output_cfg_t &output_cfg) {
		auto &extra_str = param->extra_str;
		output_cfg_t output_cfg_new = output_cfg;
		for (auto &item : output_cfg_modifiers) {
			if (!extra_str.empty() && item.first != extra_str) {
				continue;
			}
			item.second(output_cfg_new);
		}
		hb_disp_set_output_cfg_id(&output_cfg_new, id);
	};

	const std::vector<std::string> need_before_start_apis{
		"set_timing",
	};
	std::vector<std::string> support_nolimit_apis;
	for (auto &item : cfg_api_calls) {
		auto &apis = need_before_start_apis;
		if (std::find(apis.begin(), apis.end(), item.first) == apis.end()) {
			support_nolimit_apis.push_back(item.first);
		}
	}

	auto hook_before_start = [&](
		int id, disp_test_params_t *param) {
		auto &extra_str = param->extra_str;
		for (auto &item : need_before_start_apis) {
			auto &api_type = item;
			auto &api_call = cfg_api_calls[api_type];
			if (!extra_str.empty() && extra_str != api_type) {
				continue;
			}
			api_call(id);
		}
	};

	auto hook_before_wait_frame = [support_nolimit_apis](
		int id, disp_test_params_t *param, hbn_vnode_image_t *imgs) {
		auto &extra_str = param->extra_str;
		std::vector<std::string> black_apis = { // impact on CRC/md5 check, mask it
			"set_gamma", "out_upscale",
		};
		for (auto &item : support_nolimit_apis) {
			auto &api_type = item;
			auto &api_call = cfg_api_calls[api_type];
			if (!extra_str.empty()) {
				if (extra_str != api_type) {
					continue;
				}
			} else if (std::find(black_apis.begin(), black_apis.end(), api_type) != black_apis.end()) {
				continue;
			}
			if (api_type == "get_upscaling") {
				upscaling_cfg_t upscaling_cfg;
				upscaling_cfg.layer_no = 0;
				EXPECT_EQ(hb_disp_get_upscaling_cfg_id(&upscaling_cfg, id), 0);
				continue;
			}
			if (api_type == "set_layer") {
				// scaling dst size out of range
				// EXPECT_EQ(hb_disp_set_layer_cfg_id(0, 1920, 1080/2, 0, 100, id), 0);
				continue;
			}
			if (api_type == "set_gamma") {
				float32_t gamma = 1.5f;
				EXPECT_EQ(hb_disp_set_gamma_cfg_id(gamma, id), 0);
				continue;
			}
			api_call(id);
			if (api_type == "layer_on") {
				int i = 1; // layer_id
				EXPECT_EQ(hb_disp_set_video_bufaddr_id(
					id, i, imgs[i].buffer.virt_addr[0], imgs[i].buffer.virt_addr[1]), 0);
			}
			if (api_type == "layer_off") {
				// make sure layer0 still is on
				EXPECT_EQ(hb_disp_layer_on_id(0, id), 0);
			}
		}
	};

	auto hook_before_set_chan_cfg = [](
		disp_test_params_t *param, channel_base_cfg_t &ichn_cfg) {
		auto &extra_str = param->extra_str;
		for (auto &item : channel_base_cfg_modifiers) {
			auto &cfg_type = item.first;
			auto &cfg_modifier = item.second;
			if (!extra_str.empty() && extra_str != cfg_type) {
				continue;
			}
			cfg_modifier(ichn_cfg);
		}
	};

	struct test_cxt {
		uint32_t crc_err = 0;
		uint32_t crc_cnt = 0;
	};
	auto hook_on_get_frame = [](
		int id, int k, disp_test_params_t *param, hb_mem_graphic_buf_t &out_buf, test_cxt &tcxt) {
		int ret;
		char name[200];
		int skip_frame = 2;
		snprintf(name, sizeof(name), "idu%d_func_all_api_%dx%d_nv12_%d.yuv", id, out_buf.width, out_buf.height, k%10);
		if (k < skip_frame) {
			return;
		}
		if (param->dump > 0) {
			param->dump--;
			disp_save_file(name, out_buf.virt_addr, out_buf.size, out_buf.plane_cnt);
		}
		if (param->check_crc) {
			uint32_t crc = 0;
			hb_disp_get_display_capture_crc_id(id, &crc);
			if (k == skip_frame) {
				if (crc == param->golden_crc[0]) {
					tcxt.crc_cnt = 0;
				} else if (crc == param->golden_crc[1]) {
					tcxt.crc_cnt = 1;
				} else {
					;
				}
			}
			EXPECT_EQ(crc, param->golden_crc[tcxt.crc_cnt%2]);
			if (crc != param->golden_crc[tcxt.crc_cnt%2]) {
				disp_gtest_err("Compare output CRC failed [%x] expect[%x or %x]",
					crc, param->golden_crc[0], param->golden_crc[1]);
				tcxt.crc_err++;
				if (crc == param->golden_crc[(tcxt.crc_cnt+1)%2]) {
					tcxt.crc_cnt++;
				}
				std::stringstream ss;
				ss << "crcerr_" << &vnode_cfg[50] << "_" << name;
				disp_save_file((char*)ss.str().c_str(), out_buf.virt_addr, out_buf.size, out_buf.plane_cnt);
			}
			tcxt.crc_cnt++;
		}
		if (param->check_md5) {
			int size = 0;
			for (int j = 0; j < out_buf.plane_cnt; j++) {
				size += out_buf.size[j];
			}
			if (param->check_md5) {
				int size = 0;
				for (int j = 0; j < out_buf.plane_cnt; j++) {
					size += out_buf.size[j];
				}
				ret = disp_compare_md5_v3(out_buf.virt_addr[0], size, param->md5);
				if (ret) {
					param->ret = ret;
					disp_gtest_err("Compare PIPE[%d] md5 failed[%d]", param->idu_id, ret);

					snprintf(name, sizeof(name), "/userdata/idu%d_md5err_f%d_%s.bin", param->idu_id, k, &vnode_cfg[50]);
					disp_save_file(name, out_buf.virt_addr, out_buf.size, out_buf.plane_cnt);
				}
			}
		}
	};

	// main test pass
	auto idu_test_pass = [&](int id, disp_test_params_t *param) {
		disp_gtest_info("idu_func_all_api idu%d begin", id);

		struct test_cxt tcxt;
		channel_base_cfg_t ichn_cfgs[IDU_ICHN_NUM] = {0};
		hbn_vnode_image_t imgs[IDU_ICHN_NUM] = {0};
		output_cfg_t output_cfg = {0};
		hb_mem_graphic_buf_t out_buf = {0};

		// test params check
		param->ret = 0;
		param->idu_id = id;
		check_display_test_params(param);
		precheck_extra_str(param->extra_str);

		// init
		ASSERT_EQ(hb_disp_init_dev_cfg(id, param->vnode_cfg), 0);

		// get,set cfg before start
		for (uint32_t i = 0; i < IDU_ICHN_NUM; i++) {
			auto &ichn_cfg = ichn_cfgs[i];
			auto &img = imgs[i];
			ASSERT_EQ(hb_disp_get_channel_cfg_id(i, &ichn_cfg, id), 0);

			// alloc feedback hbmem buffer
			ASSERT_EQ(hbn_alloc_graphic_buffer(
				&img, ichn_cfg.width, ichn_cfg.height, 0, ichn_cfg.format), 0);
			// validation ichn buffer
			auto bpp = hbmem_format_to_bpp(ichn_cfg.format);
			auto stride = ichn_cfg.width * bpp;
			auto vstride = ichn_cfg.height;
			ASSERT_EQ(hb_disp_check_video_bufaddr_valid_id(stride * vstride, i, id), 0);
			// prepare pattern
			if (param->set_pattern == 0) {
				config_to_file(param->pattern, ichn_cfg.format, ichn_cfg.width, ichn_cfg.height);
			}
			read_pattern_file(param->pattern, &img.buffer);
		}

		// hb_disp_get_output_cfg_id
		ASSERT_EQ(hb_disp_get_output_cfg_id(&output_cfg, id), 0);
		hook_before_set_output_cfg(id, param, output_cfg);
		// hb_disp_set_output_cfg_id
		ASSERT_EQ(hb_disp_set_output_cfg_id(&output_cfg, id), 0);

		hook_before_start(id, param);

		// start
		ASSERT_EQ(hb_disp_start_id(id), 0);

		// get,put frame loop
		for (uint32_t k = 0; k < param->loop_cnt; k++) {
			// get,set dynamic cfg
			output_dynamic_cfg_t dynamic_cfg;
			dynamic_cfg.bgmode = output_cfg.bgmode;
			dynamic_cfg.bgcolor = output_cfg.bgcolor;
			dynamic_cfg.bt601_709_sel = output_cfg.bt601_709_sel;
			dynamic_cfg.ppcon1 = output_cfg.ppcon1;
			dynamic_cfg.ppcon2 = output_cfg.ppcon2;
			dynamic_cfg.gamma_cfg = output_cfg.gamma_cfg;
			EXPECT_EQ(hb_disp_set_output_dynamic_cfg_id(&dynamic_cfg, id), 0);

			// set_channel_cfg
			for (int i = 0; i < IDU_ICHN_NUM; i++) {
				if (ichn_cfgs[i].enable != 1) {
					continue;
				}
				EXPECT_EQ(hb_disp_set_video_bufaddr_id(
					id, i, imgs[i].buffer.virt_addr[0], imgs[i].buffer.virt_addr[1]), 0);
				auto ichn_cfg_tmp = ichn_cfgs[i];
				hook_before_set_chan_cfg(param, ichn_cfg_tmp);
				EXPECT_EQ(hb_disp_set_channel_cfg_id(i, &ichn_cfg_tmp, id), 0);
			}

			hook_before_wait_frame(id, param, imgs);

			if (k == 0) {
				if (output_cfg.wb_cfg.enable) {
					EXPECT_EQ(hb_disp_get_capture_buf_id(id, 30000, &out_buf), 0);

					EXPECT_EQ(hb_disp_release_capture_buf_id(id, &out_buf), 0);
				}
			}

			// wait frame done
			if (output_cfg.wb_cfg.enable) {
				EXPECT_EQ(hb_disp_get_capture_buf_id(id, 30000, &out_buf), 0);
				hook_on_get_frame(id, k, param, out_buf, tcxt);
				EXPECT_EQ(hb_disp_release_capture_buf_id(id, &out_buf), 0);
			} else if (output_cfg.csi_tx_cfg.enable || output_cfg.dsi_cfg.enable) {
				EXPECT_EQ(hb_disp_get_disp_done_sync_id(id, 1), 0);
			}
		}

		// stop
		EXPECT_EQ(hb_disp_stop_id(id), 0);

		// free hbmem buffer
		for (uint32_t i = 0; i < IDU_ICHN_NUM; i++) {
			hb_mem_free_buf_with_vaddr((uint64_t)imgs[i].buffer.virt_addr[0]);
		}

		// deinit
		EXPECT_EQ(param->ret, 0);
		EXPECT_EQ(hb_disp_close_id(id), 0);

		disp_gtest_info("idu_func_all_api idu%d end", id);
	};

	// test start point
	// init hbmem
	hb_mem_module_open();

	disp_test_params_t params[MAX_DISP_NUM] = {0, 0};

	std::vector<int> idu_ids;
	for (uint32_t i = 0; i < MAX_DISP_NUM; i++) {
		if (!(idu_idx & (i + 1))) {
			continue;
		}
		idu_ids.push_back(i);
	}

	// idu thread
	std::vector<std::thread> idu_test_ths;
	for (auto id : idu_ids) {
		idu_test_ths.push_back(std::move(std::thread(idu_test_pass, id, &params[id])));
	}
	for (auto &th : idu_test_ths) {
		th.join();
	}
}

static int32_t cmp_timing(disp_timing_t *l, disp_timing_t *r)
{
	if (r->hbp != l->hbp ||
		r->hfp != l->hfp ||
		r->hs != l->hs ||
		r->vbp != l->vbp ||
		r->vfp != l->vfp ||
		r->vs != l->vs ||
		r->pix_rate != l->pix_rate) {
		disp_gtest_err("timing-r: %d %d %d %d %d %d %d", r->hbp, r->hfp, r->hs, r->vbp, r->vfp, r->vs, r->pix_rate);
		disp_gtest_err("timing-l: %d %d %d %d %d %d %d", l->hbp, l->hfp, l->hs, l->vbp, l->vfp, l->vs, l->pix_rate);
		return -1;
	}

	return 0;
}

void* idu_feedback_start_cfg_stop_loopback_work_func(void *data)
{
	channel_base_cfg_t ichn_cfg[IDU_ICHN_NUM] = {0, };
	output_cfg_t output_cfg = {0};
	hbn_vnode_image_t img[IDU_ICHN_NUM] = {0, };
	hb_mem_graphic_buf_t out_buf = { 0 };
	uint32_t i, size = 0, md5_err = 0, crc_err = 0, crc_cnt = 0, frame_cnt = 0;
	uint32_t crc = 0;
	uint32_t bpp, stride, vstride;
	disp_test_params_t *param = (disp_test_params_t *)data;
	int32_t ret = 0, j, disp_done = 0;
	char name[50];
	struct timespec now, get, rel;
	uint64_t now_us = 0;
	param->flow_end = 0;
	param->flow_ready = 0;
	disp_timing_t tmp_timing = {0};
	disp_timing_t set_timing = {950, 1000, 5, 31, 205, 5, 0, 153600};
	for (i = 0; i < IDU_ICHN_NUM; i++) {
		memset(&ichn_cfg[i], 0, sizeof(channel_base_cfg_t));
		ret = hb_disp_get_channel_cfg_id(i, &ichn_cfg[i], param->idu_id);
		if (ret) {
			param->ret = ret;
			disp_gtest_err("failed to get channel%d config[%d]", i, ret);
			return NULL;
		}
		if (ichn_cfg[i].enable != 1) {
			continue;
		}
		bpp = hbmem_format_to_bpp(ichn_cfg[i].format);
		stride = bpp * ichn_cfg[i].width;
		vstride = ichn_cfg[i].height;
		ret = hbn_alloc_graphic_buffer(&img[i], ichn_cfg[i].width, ichn_cfg[i].height, 0, ichn_cfg[i].format);
		if (ret) {
			param->ret = ret;
			disp_gtest_err("failed to alloc channel%d input buffer[%d]", i, ret);
			goto err_idu_loopback;
		}

		ret = hb_disp_check_video_bufaddr_valid_id(stride * vstride, i, param->idu_id);
		if (ret) {
			param->ret = ret;
			disp_gtest_err("failed to check channel%d buffer vaild[%d]", i, ret);
			goto err_idu_loopback;
		}

		if (param->set_pattern == 0) {
			config_to_file(param->pattern, ichn_cfg[i].format, ichn_cfg[i].width, ichn_cfg[i].height);
			disp_gtest_dbg("Use pattern:%s", param->pattern);
			read_pattern_file(param->pattern, &img[i].buffer);
		} else {
			read_pattern_file(param->pattern, &img[i].buffer);
			disp_gtest_dbg("Use set pattern:%s", param->pattern);
		}
	}

	disp_gtest_dbg("[Step 1] Get output cfg");
	ret = hb_disp_get_output_cfg_id(&output_cfg, param->idu_id);
	if (ret) {
		param->ret = ret;
		disp_gtest_err("failed to get idu%d output config[%d]", param->idu_id, ret);
		goto err_idu_loopback;
	}

	if ((output_cfg.csi_tx_cfg.enable || output_cfg.dsi_cfg.enable)) {
		if (output_cfg.enable) {
			while(param->flow_end == 0) {
				for (i = 0; i < IDU_ICHN_NUM; i++){
					if (ichn_cfg[i].enable != 1) {
						continue;
					}
					ret = hb_disp_set_video_bufaddr_id(param->idu_id, i, img[i].buffer.virt_addr[0], img[i].buffer.virt_addr[1]);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to set channel%d buffer[%d]", i, ret);
						goto err_idu_loopback;
					}
				}

				if (frame_cnt == 0) {
					ret = hb_disp_start_id(param->idu_id);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to start idu%d [%d]\n", param->idu_id, ret);
						goto err_idu_loopback;
					}
					usleep(1000);
					ret = hb_disp_stop_id(param->idu_id);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to stop idu%d [%d]\n", param->idu_id, ret);
						goto err_idu_loopback;
					}
					memcpy(&tmp_timing, &output_cfg.timing, sizeof(disp_timing_t));
					memcpy(&output_cfg.timing, &set_timing, sizeof(disp_timing_t));
					ret = hb_disp_set_output_cfg_id(&output_cfg, param->idu_id);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to set idu%d output [%d]\n", param->idu_id, ret);
						goto err_idu_loopback;
					}

					ret = hb_disp_get_output_cfg_id(&output_cfg, param->idu_id);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to get idu%d output [%d]\n", param->idu_id, ret);
						goto err_idu_loopback;
					}

					if (cmp_timing(&set_timing, &output_cfg.timing)) {
						param->ret = -1;
						disp_gtest_err("check set get idu%d output failed[%d]\n", param->idu_id, ret);
						goto err_idu_loopback;
					}

					ret = hb_disp_set_timing_id(&tmp_timing, param->idu_id);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to set idu%d timing [%d]\n", param->idu_id, ret);
						goto err_idu_loopback;
					}

					ret = hb_disp_get_output_cfg_id(&output_cfg, param->idu_id);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to get idu%d output [%d]\n", param->idu_id, ret);
						goto err_idu_loopback;
					}

					if (cmp_timing(&tmp_timing, &output_cfg.timing)) {
						param->ret = -1;
						disp_gtest_err("check set get idu%d timing failed[%d]\n", param->idu_id, ret);
						goto err_idu_loopback;
					}

					ret = hb_disp_start_id(param->idu_id);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to restart idu%d [%d]\n", param->idu_id, ret);
						goto err_idu_loopback;
					}
				}

				if (output_cfg.wb_cfg.enable) {
					disp_gtest_dbg("[L%d]try get capture buffer", frame_cnt);
					ret = hb_disp_get_capture_buf_id(param->idu_id, 30000, &out_buf);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to get idu%d output buffer[%d]", param->idu_id, ret);
						goto err_idu_loopback;
					}
					clock_gettime(CLOCK_MONOTONIC, &get);

					if (param->check_crc) {
						hb_disp_get_display_capture_crc_id(param->idu_id, &crc);
						if (frame_cnt == 0) {
							if (crc == param->golden_crc[0]) {
								crc_cnt = 0;
							} else if (crc == param->golden_crc[1]) {
								crc_cnt = 1;
							}
						}
						if (crc != param->golden_crc[crc_cnt%2]) {
							disp_gtest_err("Compare output CRC failed [%x] expect[%x]",
								crc, param->golden_crc[crc_cnt%2]);
							crc_err++;
							if (crc == param->golden_crc[(crc_cnt+1)%2]) {
								crc_cnt++;
							}
						}

						crc_cnt++;
					}

					if (param->dump) {
						clock_gettime(CLOCK_MONOTONIC, &now);
						now_us = now.tv_sec*1000000 + now.tv_nsec/1000;
						snprintf(name, sizeof(name), "./idu%d_feedback_f%d_t%ld.bin", param->idu_id, frame_cnt, now_us);
						disp_save_file(name, out_buf.virt_addr, out_buf.size, out_buf.plane_cnt);
						param->dump--;
					}

					if (param->check_md5) {
						size = 0;
						for (j = 0; j < out_buf.plane_cnt; j++) {
							size += out_buf.size[j];
						}
						ret = disp_compare_md5_v3(out_buf.virt_addr[0], size, param->md5);
						if (ret) {
							md5_err++;
							disp_gtest_err("Compare output[%s] md5 failed[%d]", name, ret);
						}
					}

					clock_gettime(CLOCK_MONOTONIC, &rel);
					disp_gtest_dbg("[L%d]try release capture buffer, hold time %ldus", frame_cnt,
								(rel.tv_sec*1000000 + rel.tv_nsec/1000)
								- (get.tv_sec*1000000 + get.tv_nsec/1000));
					ret = hb_disp_release_capture_buf_id(param->idu_id, &out_buf);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to release idu%d output buffer[%d]", param->idu_id, ret);
						goto err_idu_loopback;
					}

					if (frame_cnt%100 == 0) {
						disp_gtest_err("PIPE[%d] Loop[%lld] MD5 FAILED[%d] CRC FAILED[%d]", param->idu_id, frame_cnt, md5_err, crc_err);
					}

				} else {
					if (output_cfg.oneshot_en) {
						ret = hb_disp_set_disp_oneshot_trigger_id(param->idu_id);
						if (ret) {
							param->ret = ret;
							disp_gtest_err("failed to set idu%d oneshot[%d]\n", i, ret);
							goto err_idu_loopback;
						}
						do {
							disp_done = hb_disp_get_display_done_id(param->idu_id);
						}while (disp_done == 0);

						if (disp_done < 0) {
							param->ret = disp_done;
							disp_gtest_err("failed to get idu%d oneshot done[%d]\n", param->idu_id, disp_done);
							goto err_idu_loopback;
						}
						param->flow_ready = 1;
						disp_gtest_dbg("get idu%d oneshot done[%d]\n", param->idu_id, disp_done);
					} else {
						ret = hb_disp_get_disp_done_sync_id(param->idu_id, 1);
						if (ret) {
							param->ret = ret;
							disp_gtest_err("failed to wait idu%d vsync [%d]\n", param->idu_id, ret);
							goto err_idu_loopback;
						}
						param->flow_ready = 1;	//wait for dphy start
					}
				}
				frame_cnt ++;
				if (loop_back == 0 && frame_cnt == param->loop_cnt) {
					param->flow_end = 1;
				}
			}

			if (md5_err != 0) {
				param->ret = -1;
				disp_gtest_err("Loop[%d] md5 failed[%d]", param->loop_cnt, md5_err);
				goto err_idu_loopback;
			}

			if (crc_err != 0) {
				param->ret = -1;
				disp_gtest_err("Loop[%d] CRC failed[%d]", param->loop_cnt, crc_err);
				goto err_idu_loopback;
			}


		} else {
			ret = hb_disp_start_id(param->idu_id);
			if (ret) {
				param->ret = ret;
				disp_gtest_err("failed to start idu%d [%d]", param->idu_id, ret);
				goto err_idu_loopback;
			}
			do {
				usleep(1000);
			} while (param->flow_end == 0);
		}
	} else {

		disp_gtest_err("loopback case should't disable csi or dsi");
	}

	ret = hb_disp_stop_id(param->idu_id);
	if (ret) {
		param->ret = ret;
		disp_gtest_err("failed to stop idu%d [%d]", param->idu_id, ret);
		goto err_idu_loopback;
	}

err_idu_loopback:
	for (i = 0; i < IDU_ICHN_NUM; i++) {
		if (ichn_cfg[i].enable != 1) {
			continue;
		}
		// hb_mem_invalidate_buf_with_vaddr((uint64_t)img[i].buffer.virt_addr[0], img[i].buffer.size[0]);
		hb_mem_free_buf_with_vaddr((uint64_t)img[i].buffer.virt_addr[0]);
	}

	return NULL;
}


TEST_F(DispVnodeFuncTest, feedback_idu_start_cfg_stop_loopback_rx)
{
	disp_gtest_dbg("------- Test case DispVnodeFuncTest feedback_idu -----");
	disp_test_params_t params[MAX_DISP_NUM] = {0, 0};
	int32_t ret;
	uint32_t i;

	hb_mem_module_open();

	// display test params check
	for (i = 0; i < MAX_DISP_NUM; i++) {
		camera_param->param[i] = NULL;
		if ((idu_idx & (i + 1))) {
			check_display_test_params(&params[i]);
			params[i].idu_id = i;
			params[i].ret = 0;
			disp_gtest_dbg("------- IDU%d config %s -----", i, params[i].vnode_cfg);
			ASSERT_EQ(hb_disp_init_dev_cfg(i, params[i].vnode_cfg), 0);
			camera_param->param[i] = &params[i];
		}
	}

	// idu feedback thread
	for (i = 0; i < MAX_DISP_NUM; i++) {
		if (!(idu_idx & (i + 1))) {
			continue;
		}
		ret = pthread_create(&params[i].thread_id, NULL, idu_feedback_start_cfg_stop_loopback_work_func,
					(void *)(&params[i]));
		EXPECT_EQ(ret, 0);
	}

	// initialize camera and vlow for loopback
	if (loop_back) {
		ret = camera_vflow_init_all(camera_param);
		if (ret < 0) {
			disp_gtest_err("vflow_init_all() error %d\n", ret);
			EXPECT_EQ(ret, 0);
		}
		camera_loopback_start(camera_param);
		ASSERT_EQ(0, camera_param->ret);

	}

	if (loop_back) {
		signal(SIGINT, intHandler);

		while (((params[0].flow_end == 0) && (camera_param->param[0] != NULL)) ||
			((params[1].flow_end == 0) && (camera_param->param[1] != NULL))) {
			usleep(100000);
		}
	}


	if (loop_back) {
		pthread_join(camera_param->camera_start_thread_id, NULL);
		for (i = 0; i < MAX_DISP_NUM; i++) {
			if (camera_param->param[i] == NULL) {
				continue;
			}
			pthread_join(camera_param->param[i]->loop_thread_id, NULL);
		}
		camera_vflow_stop_all(camera_param);
		hbn_camera_init_cfg(NULL);
		camera_vflow_destroy_all(camera_param);
	}

	for (i = 0; i < MAX_DISP_NUM; i++) {
		if (!(idu_idx & (i + 1))) {
			continue;
		}
		pthread_join(params[i].thread_id, NULL);
		EXPECT_EQ(params[i].ret, 0);
		EXPECT_EQ(hb_disp_close_id(params[i].idu_id), 0);
	}
}


void* idu_feedback_layer_ctrl_loopback_work_func(void *data)
{
	channel_base_cfg_t ichn_cfg[IDU_ICHN_NUM] = {0, };
	output_cfg_t output_cfg = {0};
	hbn_vnode_image_t img[IDU_ICHN_NUM] = {0, };
	hb_mem_graphic_buf_t out_buf = { 0 };
	uint32_t i, size = 0, md5_err = 0, crc_err = 0, crc_cnt = 0, frame_cnt = 0;
	uint32_t crc = 0;
	uint32_t bpp, stride, vstride;
	disp_test_params_t *param = (disp_test_params_t *)data;
	int32_t ret = 0, j, disp_done = 0;
	char name[50];
	struct timespec now, get, rel;
	uint64_t now_us = 0;
	param->flow_end = 0;
	param->flow_ready = 0;

	for (i = 0; i < IDU_ICHN_NUM; i++) {
		memset(&ichn_cfg[i], 0, sizeof(channel_base_cfg_t));
		ret = hb_disp_get_channel_cfg_id(i, &ichn_cfg[i], param->idu_id);
		if (ret) {
			param->ret = ret;
			disp_gtest_err("failed to get channel%d config[%d]", i, ret);
			return NULL;
		}
		// if (ichn_cfg[i].enable != 1) {
		// 	continue;
		// }
		bpp = hbmem_format_to_bpp(ichn_cfg[i].format);
		stride = bpp * ichn_cfg[i].width;
		vstride = ichn_cfg[i].height;
		ret = hbn_alloc_graphic_buffer(&img[i], ichn_cfg[i].width, ichn_cfg[i].height, 0, ichn_cfg[i].format);
		if (ret) {
			param->ret = ret;
			disp_gtest_err("failed to alloc channel%d input buffer[%d]", i, ret);
			goto err_idu_loopback;
		}

		ret = hb_disp_check_video_bufaddr_valid_id(stride * vstride, i, param->idu_id);
		if (ret) {
			param->ret = ret;
			disp_gtest_err("failed to check channel%d buffer vaild[%d]", i, ret);
			goto err_idu_loopback;
		}

		if (param->set_pattern == 0) {
			config_to_file(param->pattern, ichn_cfg[i].format, ichn_cfg[i].width, ichn_cfg[i].height);
			disp_gtest_dbg("Use pattern:%s", param->pattern);
			read_pattern_file(param->pattern, &img[i].buffer);
		} else {
			read_pattern_file(param->pattern, &img[i].buffer);
			disp_gtest_dbg("Use set pattern:%s", param->pattern);
		}
	}

	disp_gtest_dbg("[Step 1] Get output cfg");
	ret = hb_disp_get_output_cfg_id(&output_cfg, param->idu_id);
	if (ret) {
		param->ret = ret;
		disp_gtest_err("failed to get idu%d output config[%d]", param->idu_id, ret);
		goto err_idu_loopback;
	}

	if ((output_cfg.csi_tx_cfg.enable || output_cfg.dsi_cfg.enable) || output_cfg.enable) {
		if (output_cfg.enable) {
			while(param->flow_end == 0) {
				for (i = 0; i < IDU_ICHN_NUM; i++){
					if (ichn_cfg[i].enable != 1) {
						continue;
					}
					ret = hb_disp_set_video_bufaddr_id(param->idu_id, i, img[i].buffer.virt_addr[0], img[i].buffer.virt_addr[1]);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to set channel%d buffer[%d]", i, ret);
						goto err_idu_loopback;
					}
				}

				if (frame_cnt == 0) {
					ret = hb_disp_start_id(param->idu_id);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to start idu%d [%d]\n", param->idu_id, ret);
						goto err_idu_loopback;
					}

				}
				EXPECT_EQ(hb_disp_layer_on_id(1, 0), 0);
				EXPECT_EQ(hb_disp_set_video_bufaddr_id(
					0, 1, img[1].buffer.virt_addr[0], img[1].buffer.virt_addr[1]), 0);

				if (output_cfg.wb_cfg.enable) {
					disp_gtest_dbg("[L%d]try get capture buffer", frame_cnt);
					ret = hb_disp_get_capture_buf_id(param->idu_id, 30000, &out_buf);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to get idu%d output buffer[%d]", param->idu_id, ret);
						goto err_idu_loopback;
					}
					clock_gettime(CLOCK_MONOTONIC, &get);
					// EXPECT_EQ(hb_disp_layer_off_id(1, 0), 0);

					if (param->check_crc) {
						hb_disp_get_display_capture_crc_id(param->idu_id, &crc);
						if (frame_cnt == 0) {
							if (crc == param->golden_crc[0]) {
								crc_cnt = 0;
							} else if (crc == param->golden_crc[1]) {
								crc_cnt = 1;
							}
						}
						if (crc != param->golden_crc[crc_cnt%2]) {
							disp_gtest_err("Compare output CRC failed [%x] expect[%x]",
								crc, param->golden_crc[crc_cnt%2]);
							crc_err++;
							if (crc == param->golden_crc[(crc_cnt+1)%2]) {
								crc_cnt++;
							}
						}

						crc_cnt++;
					}

					if (param->dump) {
						clock_gettime(CLOCK_MONOTONIC, &now);
						now_us = now.tv_sec*1000000 + now.tv_nsec/1000;
						snprintf(name, sizeof(name), "./idu%d_feedback_f%d_t%ld.yuv", param->idu_id, frame_cnt, now_us);
						disp_save_file(name, out_buf.virt_addr, out_buf.size, out_buf.plane_cnt);
						param->dump--;
					}

					if (param->check_md5) {
						size = 0;
						for (j = 0; j < out_buf.plane_cnt; j++) {
							size += out_buf.size[j];
						}
						ret = disp_compare_md5_v3(out_buf.virt_addr[0], size, param->md5);
						if (ret) {
							md5_err++;
							disp_gtest_err("Compare output[%s] md5 failed[%d]", name, ret);
						}
					}

					clock_gettime(CLOCK_MONOTONIC, &rel);
					disp_gtest_dbg("[L%d]try release capture buffer, hold time %ldus", frame_cnt,
								(rel.tv_sec*1000000 + rel.tv_nsec/1000)
								- (get.tv_sec*1000000 + get.tv_nsec/1000));
					ret = hb_disp_release_capture_buf_id(param->idu_id, &out_buf);
					if (ret) {
						param->ret = ret;
						disp_gtest_err("failed to release idu%d output buffer[%d]", param->idu_id, ret);
						goto err_idu_loopback;
					}

					if (frame_cnt%100 == 0) {
						disp_gtest_err("PIPE[%d] Loop[%lld] MD5 FAILED[%d] CRC FAILED[%d]", param->idu_id, frame_cnt, md5_err, crc_err);
					}

				} else {
					if (output_cfg.oneshot_en) {
						ret = hb_disp_set_disp_oneshot_trigger_id(param->idu_id);
						if (ret) {
							param->ret = ret;
							disp_gtest_err("failed to set idu%d oneshot[%d]\n", i, ret);
							goto err_idu_loopback;
						}
						do {
							disp_done = hb_disp_get_display_done_id(param->idu_id);
						}while (disp_done == 0);

						if (disp_done < 0) {
							param->ret = disp_done;
							disp_gtest_err("failed to get idu%d oneshot done[%d]\n", param->idu_id, disp_done);
							goto err_idu_loopback;
						}
						param->flow_ready = 1;
						disp_gtest_dbg("get idu%d oneshot done[%d]\n", param->idu_id, disp_done);
					} else {
						ret = hb_disp_get_disp_done_sync_id(param->idu_id, 1);
						if (ret) {
							param->ret = ret;
							disp_gtest_err("failed to wait idu%d vsync [%d]\n", param->idu_id, ret);
							goto err_idu_loopback;
						}
						param->flow_ready = 1;	//wait for dphy start
					}
				}
				frame_cnt ++;
				if (loop_back == 0 && frame_cnt == param->loop_cnt) {
					param->flow_end = 1;
				}
			}

			if (md5_err != 0) {
				param->ret = -1;
				disp_gtest_err("Loop[%d] md5 failed[%d]", param->loop_cnt, md5_err);
				goto err_idu_loopback;
			}

			if (crc_err != 0) {
				param->ret = -1;
				disp_gtest_err("Loop[%d] CRC failed[%d]", param->loop_cnt, crc_err);
				goto err_idu_loopback;
			}


		} else {
			ret = hb_disp_start_id(param->idu_id);
			if (ret) {
				param->ret = ret;
				disp_gtest_err("failed to start idu%d [%d]", param->idu_id, ret);
				goto err_idu_loopback;
			}
			do {
				usleep(1000);
			} while (param->flow_end == 0);
		}
	} else {

		disp_gtest_err("loopback case should't disable csi or dsi");
	}

	ret = hb_disp_stop_id(param->idu_id);
	if (ret) {
		param->ret = ret;
		disp_gtest_err("failed to stop idu%d [%d]", param->idu_id, ret);
		goto err_idu_loopback;
	}

err_idu_loopback:
	for (i = 0; i < IDU_ICHN_NUM; i++) {
		if (ichn_cfg[i].enable != 1) {
			continue;
		}
		// hb_mem_invalidate_buf_with_vaddr((uint64_t)img[i].buffer.virt_addr[0], img[i].buffer.size[0]);
		hb_mem_free_buf_with_vaddr((uint64_t)img[i].buffer.virt_addr[0]);
	}

	return NULL;
}


TEST_F(DispVnodeFuncTest, feedback_idu_layer_ctrl_loopback_rx)
{
	disp_gtest_dbg("------- Test case DispVnodeFuncTest feedback_idu -----");
	disp_test_params_t params[MAX_DISP_NUM] = {0, 0};
	int32_t ret;
	uint32_t i;

	hb_mem_module_open();

	// display test params check
	for (i = 0; i < MAX_DISP_NUM; i++) {
		camera_param->param[i] = NULL;
		if ((idu_idx & (i + 1))) {
			check_display_test_params(&params[i]);
			params[i].idu_id = i;
			params[i].ret = 0;
			disp_gtest_dbg("------- IDU%d config %s -----", i, params[i].vnode_cfg);
			ASSERT_EQ(hb_disp_init_dev_cfg(i, params[i].vnode_cfg), 0);
			camera_param->param[i] = &params[i];
		}
	}

	// idu feedback thread
	for (i = 0; i < MAX_DISP_NUM; i++) {
		if (!(idu_idx & (i + 1))) {
			continue;
		}
		ret = pthread_create(&params[i].thread_id, NULL, idu_feedback_layer_ctrl_loopback_work_func,
					(void *)(&params[i]));
		EXPECT_EQ(ret, 0);
	}

	// initialize camera and vlow for loopback
	if (loop_back) {
		ret = camera_vflow_init_all(camera_param);
		if (ret < 0) {
			disp_gtest_err("vflow_init_all() error %d\n", ret);
			EXPECT_EQ(ret, 0);
		}
		camera_loopback_start(camera_param);
		ASSERT_EQ(0, camera_param->ret);

	}

	if (loop_back) {
		signal(SIGINT, intHandler);

		while (((params[0].flow_end == 0) && (camera_param->param[0] != NULL)) ||
			((params[1].flow_end == 0) && (camera_param->param[1] != NULL))) {
			usleep(100000);
		}
	}


	if (loop_back) {
		pthread_join(camera_param->camera_start_thread_id, NULL);
		for (i = 0; i < MAX_DISP_NUM; i++) {
			if (camera_param->param[i] == NULL) {
				continue;
			}
			pthread_join(camera_param->param[i]->loop_thread_id, NULL);
		}
		camera_vflow_stop_all(camera_param);
		hbn_camera_init_cfg(NULL);
		camera_vflow_destroy_all(camera_param);
	}

	for (i = 0; i < MAX_DISP_NUM; i++) {
		if (!(idu_idx & (i + 1))) {
			continue;
		}
		pthread_join(params[i].thread_id, NULL);
		EXPECT_EQ(params[i].ret, 0);
		EXPECT_EQ(hb_disp_close_id(params[i].idu_id), 0);
	}
}
